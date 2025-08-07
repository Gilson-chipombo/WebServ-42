/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   multiplexing.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgermano <dgermano@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/18 14:52:57 by dgermano          #+#    #+#             */
/*   Updated: 2025/08/07 11:46:39 by dgermano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/webserv.hpp"

int createEpollInstance(std::map<int, Server*> servs)
{
    int epoll_fd = epoll_create(1);

    if (epoll_fd == -1) {
		Announcer::error("Server", "Epoll create fail");
        return -1;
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
    ev.events = EPOLLIN;
    ev.data.fd = addToFd;

    if (epoll_ctl(epollFd, EPOLL_CTL_ADD, addToFd, &ev) == -1)
        std::runtime_error("Error adding to epoll instance");
}

void modifyEpollInstance(int epollFd, int fd, uint32_t events)
{
    struct epoll_event ev;
    ev.events = events;
    ev.data.fd = fd;

    if (epoll_ctl(epollFd, EPOLL_CTL_MOD, fd, &ev) == -1)
        std::runtime_error("Error modifying epoll instance");
}