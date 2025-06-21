/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgermano <dgermano@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 16:52:20 by dgermano          #+#    #+#             */
/*   Updated: 2025/06/21 19:25:28 by dgermano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/server.hpp"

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
}

Server::~Server() {
    for (size_t i = 0; i < _poll_fds.size(); ++i) {
        close(_poll_fds[i].fd);
    }
}

void Server::initSocket() {
    _server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (_server_fd < 0) {
        std::cerr << "Erro ao criar socket: " << std::endl;
        exit(1);
    }

    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(_port);

    if (bind(_server_fd, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        std::cerr << "Erro ao fazer bind: " << std::endl;
        exit(1);
    }

    if (listen(_server_fd, 10) < 0) {
        std::cerr << "Erro ao escutar: " << std::endl;
        exit(1);
    }

    struct pollfd listen_pollfd;
    listen_pollfd.fd = _server_fd;
    listen_pollfd.events = POLLIN;
    _poll_fds.push_back(listen_pollfd);

    std::cout << "Servidor iniciado na porta " << _port << std::endl;
}
