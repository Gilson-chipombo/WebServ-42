/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgermano <dgermano@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 11:41:01 by dgermano          #+#    #+#             */
/*   Updated: 2025/06/25 14:49:02 by dgermano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SERVER_HPP
#define SERVER_HPP
#define BUFFER_SIZE 2048
#define MAX_EVENTS 32

#include "webserv.hpp"

class Server {
    private:
        struct sockaddr_in saddr;
        struct epoll_event events[MAX_EVENTS];
        std::vector<int> _client_fds;
        int _port;
        int _server_fd;
        int _epoll_fd;
        int nfds;
        bool _running;
    
        void initSocket();
        void run();
        void handleClients();
    public:
        Server(int port);
        ~Server();

};
#endif

