/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbravo-f <gbravo-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 11:41:01 by dgermano          #+#    #+#             */
/*   Updated: 2025/06/26 20:42:34 by gbravo-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SERVER_HPP
#define SERVER_HPP
#define BUFFER_SIZE 1000000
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
        std::string method;
        std::string path;
    
        void initSocket();
        void run();
        void handleClients();
    public:
        Server(int port);
        std::string generateHttpResponse (int status, const std::string& content);
        void  parseHttpRequest(std::string buffer_clint, int socket_id);
        ~Server();
};
#endif

