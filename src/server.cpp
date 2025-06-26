/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbravo-f <gbravo-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 16:52:20 by dgermano          #+#    #+#             */
/*   Updated: 2025/06/26 15:12:58 by gbravo-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/server.hpp"

std::string content =
            "<!DOCTYPE html>"
            "<html>"
            "<head><title>WebServer</title></head>"
            "<body style='margin:0; padding:0; background-color:#282c34; color:white; "
            "display:flex; justify-content:center; align-items:center; height:100vh; font-family:sans-serif;'>"
            "<div><h1>The WebServer is running!</h1><p>Servidor rodando com sucesso </p></div>"
            "</body></html>";

const std::map<int, std::string> status_messages = {
    {200, "OK"},
    {400, "Bad Request"},
    {403, "Forbidden"},
    {404, "Not Found"},
    {404, "Method Not Allowed"},
    {500, "Internal Server Error"}
};

std::string Server::generateHttpResponse (int status, const std::string& content){
    std::stringstream  ss;
    std::ifstream file;
    std::stringstream buffer;
        
    (void) content;
    if (status == 403)
        file.open("src/errorPages/forbidden_403.html");
     else if (status == 404)
        file.open("src/errorPages/notfound_404.html");
     else if (status == 500)
        file.open("src/errorPages/internalErrorServer_500.html");
     else
        file.open("src/site.html");
    
    if (!file.is_open()){
        std::cout << "NAO abriu o file";
        exit(1);
    }    
    
    buffer << file.rdbuf();  
    
    ss << "HTTP/1.1 " << status << " " << status_messages.at(status) << "\r\n"
    << "Content-Type: "<< "text/html" << "\r\n"
    << "Content-Length: " << buffer.str().length() << "\r\n"
    << "\r\n"
    << buffer.str();
    
    return ss.str();
}


Server::Server(int port) {
    // Aqui futuramente podemos adicionar mais validacoes e lancar excecoes
    if (port < 1024 || port > 65535)
    {
        std::cerr << "Porta inválida. Use uma porta entre 1024 e 65535." << std::endl;
        exit(1);
    }
    
    _running = false;
    this->_port = port;
    this->_server_fd = -1;
    initSocket();
    run();
    handleClients();
}

Server::~Server() {
    close(_epoll_fd);
    close(_server_fd);
}

void Server::run()
{
    if (listen(_server_fd, 10) < 0) {
        std::cerr << "Error in listen: " << std::endl;
        exit(1);
    }
    
    std::cout << WHITE << "Server running on port "<< YELLOW << _port << ER << std::endl;
    
}
void Server::initSocket() {
    
    int opt = 1;
    std::memset(&saddr, 0, sizeof(saddr));
    saddr.sin_family = AF_INET;
    saddr.sin_addr.s_addr = htonl(INADDR_ANY);
    saddr.sin_port = htons(_port);
    
    _server_fd = socket(saddr.sin_family, SOCK_STREAM, 0);
    if (_server_fd < 0)
    {
        std::cerr << "Errr creating socket server: " << std::endl;
        exit(1);
    }
    setNonBlocking(_server_fd);

    setsockopt(_server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    if (bind(_server_fd, (struct sockaddr*)&saddr, sizeof(saddr)) < 0) {
        std::cerr << "Error binding: " << std::endl;
        exit(1);
    }

    std::cout << WHITE << "Server initialized on port " << YELLOW <<  _port << ER << std::endl;
}


void Server::handleClients()
{
    char buffer[BUFFER_SIZE];

    _epoll_fd = epoll_create(1);
    if (_epoll_fd == -1) {
        perror("epoll_create");
        exit(EXIT_FAILURE);
    }

    struct epoll_event ev;
    ev.events = EPOLLIN;
    ev.data.fd = _server_fd;

    if (epoll_ctl(_epoll_fd, EPOLL_CTL_ADD, _server_fd, &ev) == -1) {
        std::cerr << "Error adding server to the epoll instance" << std::endl;
        exit(EXIT_FAILURE);
    }
    
    std::cout << WHITE << "Listening..."<< ER << std::endl;
    _running = true;
    while (_running)
    {
        nfds = epoll_wait(_epoll_fd, events, MAX_EVENTS, -1);
        if (nfds < 0) {
            std::cerr << "Error in epoll_wait: " << std::endl;
            exit(EXIT_FAILURE);
        }
        if (nfds == 0) 
        {
            std::cout << "No events to handle, continuing..." << std::endl;
            continue;
        }
        for (int i = 0; i < nfds; i++)
        {
            int caddr_fd;
            if (events[i].data.fd == _server_fd) 
            {
                int client_fd;
                struct sockaddr_in caddr;
                socklen_t addrlen = sizeof(caddr);                
                client_fd = accept(_server_fd, (struct sockaddr *)&caddr, &addrlen);
                
                if (client_fd == -1) {
                    std::cerr << "Error accepting client" << std::endl;
                    continue;
                }
                setNonBlocking(client_fd);
                ev.data.fd = client_fd;
                ev.events = EPOLLIN;
                if (epoll_ctl(_epoll_fd, EPOLL_CTL_ADD, client_fd, &ev) == -1)
                {
                    std::cerr << "Error adding client in epoll_instance" << std::endl;
                    close(client_fd);
                    continue;
                }
                std::cout << "New connection sucessfuly added" << std::endl;
            } 
            else if (events[i].events & EPOLLIN) 
            {
                caddr_fd = events[i].data.fd;
                int r_bytes = recv(caddr_fd, buffer, BUFFER_SIZE, 0);
                if (r_bytes < 0) {
                    if (errno != EAGAIN && errno != EWOULDBLOCK) {
                        std::cerr << "Error reading from client [" << caddr_fd << "]" << std::endl;
                        shutdown(caddr_fd, SHUT_RDWR);
                        close(caddr_fd);
                    }
                    continue;
                }
                if (r_bytes == 0)
                {
                    std::cout << "Client [" << caddr_fd << "] disconnected" << std::endl;
                    shutdown(caddr_fd, SHUT_RDWR);
                    close(caddr_fd);
                    continue;
                }
                std::cout << "Data received from [" << caddr_fd << "] :\n" << buffer << std::endl;
                buffer[r_bytes] = '\0';
                std::string response = generateHttpResponse(200, content);
               
                ssize_t sent = send(caddr_fd, response.c_str(), response.length() , MSG_DONTWAIT);
                if (sent < 0 && errno != EAGAIN && errno != EWOULDBLOCK) {
                    std::cerr << "Error sending to client [" << caddr_fd << "]" << std::endl;
                    shutdown(caddr_fd, SHUT_RDWR);
                    close(caddr_fd);
                }
                 close(caddr_fd);   
                std::memset(buffer, 0, sizeof(buffer));
            } 
            else if (events[i].events & EPOLLOUT) 
            {
              /*  caddr_fd = events[i].data.fd;
                
                // std::this_thread::sleep_for(std::chrono::seconds(10));
                ssize_t sent = send(caddr_fd, generateHttpResponse(200, content).c_str(), content.length(), MSG_DONTWAIT);
                if (sent < 0 && errno != EAGAIN && errno != EWOULDBLOCK) {
                    std::cerr << "Error sending to client [" << caddr_fd << "]" << std::endl;
                    shutdown(caddr_fd, SHUT_RDWR);
                    close(caddr_fd);
                } else {
                    std::cout << "Ready to write data to client [" << caddr_fd << "]" << std::endl;
                }
                */
            }
            else if (events[i].events & EPOLLERR) 
                std::cerr << "\033[1;31m Error on socket\033[0m" << std::endl;
                
        }
    }
    close(_epoll_fd);
    close(_server_fd);
}