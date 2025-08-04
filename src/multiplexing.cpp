/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   multiplexing.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ansebast <ansebast@student.42luanda.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/18 14:52:57 by dgermano          #+#    #+#             */
/*   Updated: 2025/07/24 16:55:47 by ansebast         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/webserv.hpp"

int createEpollInstance(std::map<int, Server*> servs)
{
    int epoll_fd = epoll_create(1);

    if (epoll_fd == -1) {
		Announcer::error("Server", "Epoll Create");
        exit(EXIT_FAILURE);
    }

    for (std::map<int, Server*>::iterator server = servs.begin(); server != servs.end(); server++)
    {
        try
        {
            addEpollInstance(epoll_fd, server->first);
        }
        catch(const std::exception& e)
        {
            Announcer::error("Server", std::string(e.what()) + "\n");
        }
    }
    
    return epoll_fd;
}

void addEpollInstance(int epollFd, int addToFd)
{
    struct epoll_event ev;
    ev.events = EPOLLIN | EPOLLOUT;
    ev.data.fd = addToFd;

    if (epoll_ctl(epollFd, EPOLL_CTL_ADD, addToFd, &ev) == -1)
        std::runtime_error("Error adding to epoll instance");
}