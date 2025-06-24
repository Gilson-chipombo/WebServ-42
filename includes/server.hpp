/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgermano <dgermano@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 11:41:01 by dgermano          #+#    #+#             */
/*   Updated: 2025/06/24 12:28:49 by dgermano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SERVER_HPP
#define SERVER_HPP
#define BUFFER_SIZE 2048

#include "webserv.hpp"

class Server {
    private:
        struct sockaddr_in saddr;
        std::vector<int> _client_fds;
        int _port;
        int _server_fd;
        std::vector<struct pollfd> _poll_fds;
    
        void initSocket();
        void run();
    public:
        Server(int port);
        ~Server();

};
#endif

