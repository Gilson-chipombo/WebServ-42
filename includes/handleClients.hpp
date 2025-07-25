/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handleClients.hpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgermano <dgermano@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/25 11:51:32 by dgermano          #+#    #+#             */
/*   Updated: 2025/07/25 12:58:40 by dgermano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HANDLECLIENTS_HPP
#define HANDLECLIENTS_HPP
#include "webserv.hpp"

class handleClients
{
    struct bodyOfRequest {
        std::map<std::string, std::string> headers;
        std::string body;
        std::vector<bodyOfRequest> boundray;
    };
    struct HttpRequest {
        std::string method;
        std::string path;
        std::string httpVersion;
        std::map<std::string, std::string> headers;
        struct bodyOfRequest body;
    };
    
    private:
        static std::map<int, std::string> buffers;
        static std::pair<int, Server*> serv;
        static std::vector<int> clients;
        static struct epoll_event events[MAX_EVENTS];
        static bool isServerSocket;
        static size_t nfds;
        static int epollFd;
        static int caddr_fd;
    public:
        static void listen(std::map<int, Server*> servs);
};



#endif