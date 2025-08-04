/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handleClients.cpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ansebast <ansebast@student.42luanda.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/18 14:59:10 by dgermano          #+#    #+#             */
/*   Updated: 2025/07/24 16:54:23 by ansebast         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/webserv.hpp"

static int checkClients(int client, std::vector<int> clients)
{
    for (std::vector<int>::iterator it = clients.begin(); it != clients.end(); it++)
        if (*it == client)
            return 1;
    return 0;
}

void newClient(int epollFd, int _server_fd, std::vector<int>* clients)
{
    try
    {
        int client_fd = acceptClient(_server_fd);
        addEpollInstance(epollFd, client_fd);
        if(!checkClients(client_fd, *clients))
        {
            clients->push_back(client_fd);
            out.str("");
            out << "New connection accepted [" << client_fd << "]";
            Announcer::info("Server", out.str());
        }
    }
    catch(const std::exception& e)
    {
        Announcer::error("Server", std::string(e.what()) + "\n");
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
    std::map<int, std::string> clientBuffers;
    std::pair<int, Server*> serv;
    std::vector<int> clients;
    int epollFd = createEpollInstance(servs);
    struct epoll_event events[MAX_EVENTS];
    bool isServerSocket;
    size_t nfds;
    int caddr_fd;
    
    while (true)
    {
        nfds = epoll_wait(epollFd, events, MAX_EVENTS, -1);
        for (size_t i = 0; i < nfds; ++i)
        {
            caddr_fd = events[i].data.fd;
            isServerSocket = false;
            for (std::map<int, Server*>::iterator server = servs.begin(); server != servs.end(); server++)
            {
                if (caddr_fd == server->first)
                {
                    serv = *server;
                    newClient(epollFd, caddr_fd, &clients);
                    isServerSocket = true;
                    break;
                }
            }
            if (isServerSocket) break;
            if ((events[i].events & EPOLLIN))
                serv.second->communicate(&clientBuffers, caddr_fd);
			else if ((events[i].events & EPOLLOUT))
                serv.second->communicate(&clientBuffers, caddr_fd);
            else if ((events[i].events & EPOLLERR))
            {
                out.str("");
                out << "Error on socket [" << events[i].data.fd << "]" << std::endl;
                Announcer::error("Webserver", out.str());
                close(events[i].data.fd);
                clientBuffers.erase(events[i].data.fd);
            }
        }
    }
    close(epollFd);
}

