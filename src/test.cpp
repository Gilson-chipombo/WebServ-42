#include <iostream>
#include <string>
#include <map>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <sys/epoll.h>
#include <sys/socket.h>
#include <unistd.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <cstring>

#define BUFFER_SIZE 4096
#define MAX_EVENTS 100
#define MAX_CLIENTS 100
#define WEB_ROOT "./www"
#define UPLOAD_DIR "./uploads"
#define CGI_BIN "./cgi-bin"

// Estrutura para estado do cliente
struct ClientState {
    int fd;                    // Socket do cliente
    std::string read_buffer;   // Buffer para dados recebidos
    std::string write_buffer;  // Buffer para dados a enviar
    size_t bytes_sent;         // Bytes já enviados do write_buffer
    bool headers_received;     // Indica se os cabeçalhos HTTP foram recebidos
    ClientState() : fd(-1), bytes_sent(0), headers_received(false) {}
};

// Mapa de códigos de status para mensagens
const std::map<int, std::string> status_messages = {
    {200, "OK"},
    {400, "Bad Request"},
    {403, "Forbidden"},
    {404, "Not Found"},
    {405, "Method Not Allowed"},
    {500, "Internal Server Error"}
};

// Mapa de extensões para tipos MIME
const std::map<std::string, std::string> mime_types = {
    {".html", "text/html"},
    {".css", "text/css"},
    {".js", "application/javascript"},
    {".png", "image/png"},
    {".jpg", "image/jpeg"},
    {".php", "application/x-httpd-php"}
};

// Páginas de erro padrão
std::string getDefaultErrorPage(int status) {
    std::stringstream ss;
    ss << "<html><head><title>" << status << " " << status_messages.at(status)
       << "</title></head><body><h1>" << status << " " << status_messages.at(status)
       << "</h1><p>Sorry, an error occurred.</p></body></html>";
    return ss.str();
}

class Server {
private:
    int _server_fd;              // Socket do servidor
    int _epoll_fd;               // Instância epoll
    bool _running;               // Flag de controle do loop
    struct epoll_event events[MAX_EVENTS];
    ClientState clients[MAX_CLIENTS]; // Array de estados dos clientes

    // Configura socket como não bloqueante
    void setNonBlocking(int fd) {
        int flags = fcntl(fd, F_GETFL, 0);
        if (flags == -1) throw std::runtime_error("fcntl get failed");
        if (fcntl(fd, F_SETFL, flags | O_NONBLOCK) == -1)
            throw std::runtime_error("fcntl set failed");
    }

    // Gera resposta HTTP
    std::string generateHttpResponse(int status, const std::string& content, const std::string& content_type = "text/html") {
        std::stringstream ss;
        ss << "HTTP/1.1 " << status << " " << status_messages.at(status) << "\r\n"
           << "Content-Type: " << content_type << "\r\n"
           << "Content-Length: " << content.length() << "\r\n"
           << "Connection: keep-alive\r\n\r\n"
           << content;
        return ss.str();
    }

    // Lê arquivo estático
    std::string readFile(const std::string& path) {
        std::ifstream file(path, std::ios::binary);
        if (!file.is_open()) return "";
        std::stringstream buffer;
        buffer << file.rdbuf();
        return buffer.str();
    }

    // Obtém tipo MIME com base na extensão
    std::string getMimeType(const std::string& path) {
        std::string ext = std::filesystem::path(path).extension().string();
        auto it = mime_types.find(ext);
        return it != mime_types.end() ? it->second : "application/octet-stream";
    }

    // Executa script CGI (usando fork)
    std::string executeCGI(const std::string& script_path, const std::string& request_body) {
        int pipe_in[2], pipe_out[2];
        if (pipe(pipe_in) == -1 || pipe(pipe_out) == -1) return getDefaultErrorPage(500);

        pid_t pid = fork();
        if (pid == -1) {
            close(pipe_in[0]); close(pipe_in[1]);
            close(pipe_out[0]); close(pipe_out[1]);
            return getDefaultErrorPage(500);
        }
        if (pid == 0) { // Processo filho
            dup2(pipe_in[0], STDIN_FILENO);
            dup2(pipe_out[1], STDOUT_FILENO);
            close(pipe_in[0]); close(pipe_in[1]);
            close(pipe_out[0]); close(pipe_out[1]);
            execl(script_path.c_str(), script_path.c_str(), nullptr);
            exit(EXIT_FAILURE);
        }
        // Processo pai
        close(pipe_in[0]);
        close(pipe_out[1]);
        write(pipe_in[1], request_body.c_str(), request_body.length());
        close(pipe_in[1]);
        char buffer[BUFFER_SIZE];
        std::string output;
        ssize_t n;
        while ((n = read(pipe_out[0], buffer, BUFFER_SIZE)) > 0) {
            output.append(buffer, n);
        }
        close(pipe_out[0]);
        waitpid(pid, nullptr, 0);
        return output;
    }

    // Processa upload de arquivo (multipart/form-data)
    bool processFileUpload(const std::string& request_body, const std::string& boundary, std::string& response) {
        std::string upload_path = UPLOAD_DIR;
        std::filesystem::create_directory(upload_path);
        // Simples parsing de multipart/form-data
        size_t pos = request_body.find(boundary);
        if (pos == std::string::npos) {
            response = generateHttpResponse(400, getDefaultErrorPage(400));
            return false;
        }
        // Extrai o nome do arquivo e conteúdo (simplificado)
        size_t name_start = request_body.find("filename=\"", pos) + 10;
        size_t name_end = request_body.find("\"", name_start);
        std::string filename = request_body.substr(name_start, name_end - name_start);
        size_t content_start = request_body.find("\r\n\r\n", name_end) + 4;
        size_t content_end = request_body.find(boundary, content_start) - 2;
        std::string content = request_body.substr(content_start, content_end - content_start);

        std::ofstream file(upload_path + "/" + filename, std::ios::binary);
        if (!file.is_open()) {
            response = generateHttpResponse(500, getDefaultErrorPage(500));
            return false;
        }
        file.write(content.c_str(), content.length());
        file.close();
        response = generateHttpResponse(200, "<html><body><h1>File uploaded successfully</h1></body></html>");
        return true;
    }

public:
    Server(int server_fd) : _server_fd(server_fd), _epoll_fd(-1), _running(false) {
        std::filesystem::create_directory(UPLOAD_DIR);
    }

    void handleClients() {
        _epoll_fd = epoll_create(1);
        if (_epoll_fd == -1) {
            perror("epoll_create");
            exit(EXIT_FAILURE);
        }

        struct epoll_event ev;
        ev.events = EPOLLIN;
        ev.data.fd = _server_fd;
        if (epoll_ctl(_epoll_fd, EPOLL_CTL_ADD, _server_fd, &ev) == -1) {
            std::cerr << "Error adding server to epoll instance" << std::endl;
            exit(EXIT_FAILURE);
        }

        std::cout << "Listening..." << std::endl;
        _running = true;
        while (_running) {
            int nfds = epoll_wait(_epoll_fd, events, MAX_EVENTS, -1);
            if (nfds < 0) {
                std::cerr << "Error in epoll_wait" << std::endl;
                exit(EXIT_FAILURE);
            }
            if (nfds == 0) continue;

            for (int i = 0; i < nfds; i++) {
                int fd = events[i].data.fd;
                if (fd == _server_fd) { // Nova conexão
                    struct sockaddr_in caddr;
                    socklen_t addrlen = sizeof(caddr);
                    int client_fd = accept(_server_fd, (struct sockaddr*)&caddr, &addrlen);
                    if (client_fd == -1) continue;

                    setNonBlocking(client_fd);
                    int client_idx = -1;
                    for (int j = 0; j < MAX_CLIENTS; j++) {
                        if (clients[j].fd == -1) {
                            client_idx = j;
                            clients[j].fd = client_fd;
                            break;
                        }
                    }
                    if (client_idx == -1) {
                        close(client_fd);
                        continue;
                    }
                    ev.data.fd = client_fd;
                    ev.events = EPOLLIN | EPOLLOUT; // Monitora leitura e escrita
                    if (epoll_ctl(_epoll_fd, EPOLL_CTL_ADD, client_fd, &ev) == -1) {
                        close(client_fd);
                        clients[client_idx].fd = -1;
                        continue;
                    }
                    std::cout << "New client connected [" << client_fd << "]" << std::endl;
                } else { // Evento em socket de cliente
                    int client_idx = -1;
                    for (int j = 0; j < MAX_CLIENTS; j++) {
                        if (clients[j].fd == fd) {
                            client_idx = j;
                            break;
                        }
                    }
                    if (client_idx == -1) continue;
                    ClientState& client = clients[client_idx];

                    // Leitura
                    if (events[i].events & EPOLLIN) {
                        char buffer[BUFFER_SIZE];
                        ssize_t n = recv(fd, buffer, BUFFER_SIZE, 0);
                        if (n <= 0) {
                            // Desconexão ou erro
                            epoll_ctl(_epoll_fd, EPOLL_CTL_DEL, fd, nullptr);
                            close(fd);
                            client = ClientState();
                            std::cout << "Client [" << fd << "] disconnected" << std::endl;
                            continue;
                        }
                        client.read_buffer.append(buffer, n);
                        if (!client.headers_received && client.read_buffer.find("\r\n\r\n") != std::string::npos) {
                            client.headers_received = true;

                            // Parsear requisição HTTP (simplificado)
                            std::string method, path, body, boundary;
                            std::stringstream ss(client.read_buffer);
                            ss >> method >> path;
                            if (method == "GET") {
                                std::string file_path = WEB_ROOT + (path == "/" ? "/index.html" : path);
                                if (std::filesystem::exists(file_path)) {
                                    if (file_path.find(CGI_BIN) != std::string::npos) {
                                        body = executeCGI(file_path, "");
                                        client.write_buffer = generateHttpResponse(200, body, "text/html");
                                    } else {
                                        body = readFile(file_path);
                                        if (body.empty()) {
                                            client.write_buffer = generateHttpResponse(404, getDefaultErrorPage(404));
                                        } else {
                                            client.write_buffer = generateHttpResponse(200, body, getMimeType(file_path));
                                        }
                                    }
                                } else {
                                    client.write_buffer = generateHttpResponse(404, getDefaultErrorPage(404));
                                }
                            } else if (method == "POST") {
                                size_t content_length_pos = client.read_buffer.find("Content-Length: ");
                                size_t content_type_pos = client.read_buffer.find("Content-Type: multipart/form-data; boundary=");
                                if (content_length_pos != std::string::npos && content_type_pos != std::string::npos) {
                                    boundary = client.read_buffer.substr(content_type_pos + 44, client.read_buffer.find("\r\n", content_type_pos) - content_type_pos - 44);
                                    if (client.read_buffer.size() >= content_length_pos) {
                                        processFileUpload(client.read_buffer, boundary, client.write_buffer);
                                    }
                                } else {
                                    client.write_buffer = generateHttpResponse(400, getDefaultErrorPage(400));
                                }
                            } else if (method == "DELETE") {
                                std::string file_path = WEB_ROOT + path;
                                if (std::filesystem::exists(file_path) && std::filesystem::remove(file_path)) {
                                    client.write_buffer = generateHttpResponse(200, "<html><body><h1>File deleted</h1></body></html>");
                                } else {
                                    client.write_buffer = generateHttpResponse(404, getDefaultErrorPage(404));
                                }
                            } else {
                                client.write_buffer = generateHttpResponse(405, getDefaultErrorPage(405));
                            }
                        }
                    }

                    // Escrita
                    if (events[i].events & EPOLLOUT && !client.write_buffer.empty()) {
                        ssize_t sent = send(fd, client.write_buffer.c_str() + client.bytes_sent, 
                                            client.write_buffer.length() - client.bytes_sent, MSG_DONTWAIT);
                        if (sent <= 0) {
                            epoll_ctl(_epoll_fd, EPOLL_CTL_DEL, fd, nullptr);
                            close(fd);
                            client = ClientState();
                            std::cout << "Client [" << fd << "] disconnected" << std::endl;
                            continue;
                        }
                        client.bytes_sent += sent;
                        if (client.bytes_sent >= client.write_buffer.length()) {
                            client.write_buffer.clear();
                            client.bytes_sent = 0;
                            client.headers_received = false;
                            client.read_buffer.clear();
                        }
                    }

                    // Erro
                    if (events[i].events & (EPOLLERR | EPOLLHUP)) {
                        epoll_ctl(_epoll_fd, EPOLL_CTL_DEL, fd, nullptr);
                        close(fd);
                        client = ClientState();
                        std::cout << "Error or hangup on client [" << fd << "]" << std::endl;
                    }
                }
            }
        }

        // Limpeza
        close(_epoll_fd);
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].fd != -1) {
                epoll_ctl(_epoll_fd, EPOLL_CTL_DEL, clients[i].fd, nullptr);
                close(clients[i].fd);
            }
        }
        close(_server_fd);
    }
};