/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handleClients.cpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbravo-f <gbravo-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/18 14:59:10 by dgermano          #+#    #+#             */
/*   Updated: 2025/07/23 15:26:01 by gbravo-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/webserv.hpp"

void newClient(int epollFd, int _server_fd)
{
    try
    {
        int client_fd = acceptClient(_server_fd);
        addEpollInstance(epollFd, client_fd);
        std::cout << "New connection accepted (fd: " << client_fd << ")" << std::endl;
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
}

int acceptClient(int serverFd)
{
    struct sockaddr_in caddr;
    socklen_t addrlen = sizeof(caddr);
    int client_fd = accept(serverFd, (struct sockaddr *)&caddr, &addrlen);

    if (client_fd == -1)
        std::runtime_error("Error accepting connection");
    setNonBlocking(client_fd);
    return client_fd;
}

void handleClients(std::map<int, Server*> servs)
{
    int epollFd = createEpollInstance(servs);
    std::map<int, std::string> clientBuffers;
    struct epoll_event events[MAX_EVENTS];
    char buf[BUFFER_SIZE];
    size_t nfds;
    
    while (true)
    {
        nfds = epoll_wait(epollFd, events, MAX_EVENTS, -1);

        for (size_t i = 0; i < nfds; ++i)
        {
            int caddr_fd = events[i].data.fd;
            for (std::map<int, Server*>::iterator server = servs.begin(); server != servs.end(); server++)
            {
                if (caddr_fd == server->first)
                {
                    read(server->first, &buf, BUFFER_SIZE);
                    std::cout << WHITE << "SMS " << buf << std::endl;
                    newClient(epollFd, caddr_fd);
                }
                else if (events[i].events & EPOLLIN)
                    server->second->communicate(&clientBuffers, caddr_fd);
                else if (events[i].events & EPOLLERR)
                {
                    std::cerr << WHITE << "Error on socket [" << events[i].data.fd << "]" << ER << std::endl;
                    close(events[i].data.fd);
                    clientBuffers.erase(events[i].data.fd);
                }
            }
        }
    }
    close(epollFd);
}

