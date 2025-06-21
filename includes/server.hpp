/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgermano <dgermano@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 11:41:01 by dgermano          #+#    #+#             */
/*   Updated: 2025/06/21 17:39:09 by dgermano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SERVER_HPP
#define SERVER_HPP

#include "webserv.hpp"

class Server {
    private:
        int _port;
        int _server_fd;
        std::vector<struct pollfd> _poll_fds;
    
        void initSocket();
    public:
        Server(int port);
        ~Server();

};
#endif

