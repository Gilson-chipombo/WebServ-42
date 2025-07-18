/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ansebast <ansebast@student.42luanda.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 16:52:20 by dgermano          #+#    #+#             */
/*   Updated: 2025/07/18 17:16:10 by ansebast         ###   ########.fr       */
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

void Server::run()
{
    if (listen(server_fd, 10) < 0) {
        std::cerr << "Error in listen: " << std::endl;
        exit(1);
    }
    std::cout << WHITE << "Server running on port "<< YELLOW << port << ER << std::endl;
}

void Server::initSocket() {
    
    int opt = 1;
    std::memset(&saddr, 0, sizeof(saddr));
    saddr.sin_family = AF_INET;
    saddr.sin_addr.s_addr = htonl(INADDR_ANY);
    saddr.sin_port = htons(port);
    
    server_fd = socket(saddr.sin_family, SOCK_STREAM, 0);
    if (server_fd < 0)
    {
        std::cerr << "Errr creating socket server: " << std::endl;
        exit(1);
    }
    setNonBlocking(server_fd);
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    if (bind(server_fd, (struct sockaddr*)&saddr, sizeof(saddr)) < 0) {
        std::cerr << "Error binding: " << std::endl;
        exit(1);
    }

    std::cout << WHITE << "Server initialized on port " << YELLOW <<  port << ER << std::endl;
}


bool Server::isFullRequest(const std::string &requestBuffer)
{
    // std::cout << "entreiiiii" << std::endl;
    size_t header_end = requestBuffer.find("\r\n\r\n");
    if (header_end == std::string::npos) return false;

    size_t content_length_pos = requestBuffer.find("Content-Length:");
    if (content_length_pos != std::string::npos)
    {
        size_t value_start =  requestBuffer.find_first_not_of(" ", content_length_pos + 15);
        size_t value_end = requestBuffer.find("\r\n", value_start);
        int content_length = std::stoi(requestBuffer.substr(value_start, value_end));
        size_t body_start = header_end + 4;
        return requestBuffer.size() >= body_start +content_length;
    }
    //Se nao houver Content-Length, considera completo
    return true;
}
void Server::handleClients()
{
    char    buffer[BUFFER_SIZE * 2];
    struct epoll_event ev;
    std::map<int, std::string> client_buffers;
    
    epoll_fd = epoll_create(1);
    if (epoll_fd == -1) { perror("epoll_create"); exit(EXIT_FAILURE); }

    ev.events  = EPOLLIN;
    ev.data.fd = server_fd;

    if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, server_fd, &ev) == -1) { std::cerr << "Error adding server to the epoll instance" << std::endl; exit(EXIT_FAILURE); }
    std::cout << WHITE << "Listening..."<< ER << std::endl;
    while (true)
    {
        nfds = epoll_wait(epoll_fd, events, MAX_EVENTS, -1);
        if (nfds < 0) { std::cerr << "Error in epoll_wait: " << std::endl; exit(EXIT_FAILURE); }
        if (nfds == 0) { std::cout << "No events to handle, continuing..." << std::endl; continue;}
        for (int i = 0; i < nfds; i++)
        {
            int caddr_fd = -1;
            if (events[i].data.fd == server_fd) 
            {
                int client_fd;
                struct sockaddr_in caddr;
                socklen_t addrlen = sizeof(caddr);                
                client_fd = accept(server_fd, (struct sockaddr *)&caddr, &addrlen);
                
                if (client_fd == -1) { std::cerr << "Error accepting client" << std::endl; continue; }
                setNonBlocking(client_fd);
                ev.data.fd = client_fd;
                ev.events = EPOLLIN;
                if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, client_fd, &ev) == -1){ std::cerr << "Error adding client in epoll_instance" << std::endl; close(client_fd);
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

                //Acumula os dados recebidos no buffer do cliente
                client_buffers[caddr_fd] += std::string(buffer, r_bytes);
                if (isFullRequest(client_buffers[caddr_fd]))
                {
                    Server::parseHttpRequest(client_buffers[caddr_fd], caddr_fd); 
                    client_buffers.erase(caddr_fd);
                    close(caddr_fd);
                }
            } 
            else if (events[i].events & EPOLLOUT) 
            {
                std::cerr << "Erro jo socket";
                close(caddr_fd);
                client_buffers.erase(caddr_fd);
            }
        }
    }
    close(epoll_fd);
    close(server_fd);
}

Server::~Server() {
    close(epoll_fd);
    close(server_fd);
}

Server::Server(const ServerConfig::ServerArgs& config)
{
	this->config = config;
	this->port = config.port;
	this->server_fd = -1;
	this->running = false;
}

void Server::start()
{
	initSocket();
	run();
	handleClients();
}