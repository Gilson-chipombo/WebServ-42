/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handleClients.hpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgermano <dgermano@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/25 11:51:32 by dgermano          #+#    #+#             */
/*   Updated: 2025/07/28 15:35:54 by dgermano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HANDLECLIENTS_HPP
#define HANDLECLIENTS_HPP
#include "webserv.hpp"

class handleClients
{
    struct HttpRequest {
        std::string method;
        std::string path;
        std::string httpVersion;
        std::map<std::string, std::string> headers;
        std::string body;
    };
    
    private:
        static std::map<int, std::string> buffers;
        static std::map<int, Server*>::iterator serv;
        static struct epoll_event events[MAX_EVENTS];
        static size_t nfds;
        static int epollFd;
        static int caddr_fd;

    public:
        static void listen(std::map<int, Server*> servs);
};



#endif