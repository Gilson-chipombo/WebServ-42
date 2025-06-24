/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgermano <dgermano@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 16:52:20 by dgermano          #+#    #+#             */
/*   Updated: 2025/06/24 12:33:53 by dgermano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/server.hpp"

const char *http_response =
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/html\r\n"
            "Content-Length: 303\r\n"
            "\r\n"
            "<!DOCTYPE html>"
            "<html>"
            "<head><title>WebServer</title></head>"
            "<body style='margin:0; padding:0; background-color:#282c34; color:white; "
            "display:flex; justify-content:center; align-items:center; height:100vh; font-family:sans-serif;'>"
            "<div><h1>The WebServer is running!</h1><p>Servidor rodando com sucesso </p></div>"
            "</body></html>";

Server::Server(int port) {
    // Aqui futuramente podemos adicionar mais validacoes e lancar excecoes
    if (port < 1024 || port > 65535)
    {
        std::cerr << "Porta inválida. Use uma porta entre 1024 e 65535." << std::endl;
        exit(1);
    }
    this->_port = port;
    this->_server_fd = -1;
    initSocket();
    run();
}

Server::~Server() {
    for (size_t i = 0; i < _poll_fds.size(); ++i) {
        close(_poll_fds[i].fd);
    }
}

void Server::run()
{
    struct sockaddr_in caddr;
    socklen_t addrlen = sizeof(caddr);
    char buffer[BUFFER_SIZE];
    
    while (true)
    {
        int client_fd = accept(_server_fd, (struct sockaddr*)&caddr, &addrlen);
        if (client_fd < 0) {
            std::cerr << "Error accepting connection: " << std::endl;
            continue; 
        }
        std::cout << "New client connected: " << std::endl;
        recv(client_fd, &buffer, BUFFER_SIZE, 0);
        std::cout << "Received data: " << buffer << std::endl;
        send(client_fd, http_response, strlen(http_response), 0);
        close(client_fd);
        std::memset(&buffer, 0, sizeof(buffer));
        // _client_fds.push_back(client_fd);
        // for (size_t i = 0; i < _client_fds.size(); i++)
        // {
        //     int *client = &_client_fds[i];
        //     if (*client < 0)
        //     {
        //         shutdown(*client, SHUT_RDWR);
        //         std::cout << "Client disconnected: " << *client << std::endl;
        //     }
        // }
        
    }
    
    std::cout << "Server running on port " << _port << std::endl;

}
void Server::initSocket() {
    
    std::memset(&saddr, 0, sizeof(saddr));
    saddr.sin_family = AF_INET;
    saddr.sin_addr.s_addr = htonl(INADDR_ANY);
    saddr.sin_port = htons(_port);
    
    _server_fd = socket(saddr.sin_family, SOCK_STREAM, 0);
    if (_server_fd < 0) {
        std::cerr << "Errr creating socket server: " << std::endl;
        exit(1);
    }

    if (bind(_server_fd, (struct sockaddr*)&saddr, sizeof(saddr)) < 0) {
        std::cerr << "Error binding: " << std::endl;
        exit(1);
    }

    if (listen(_server_fd, 10) < 0) {
        std::cerr << "Error in listen: " << std::endl;
        exit(1);
    }

    std::cout << "Server initialized on port " << _port << std::endl;
}
