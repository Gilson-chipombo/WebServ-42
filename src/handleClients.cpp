/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handleClients.cpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgermano <dgermano@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/18 14:59:10 by dgermano          #+#    #+#             */
/*   Updated: 2025/08/07 11:29:02 by dgermano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/webserv.hpp"
#include "../includes/handleClients.hpp"

std::map<int, std::string> handleClients::buffers;
std::map<int, Server*>::iterator handleClients::serv;
struct epoll_event handleClients::events[MAX_EVENTS];
size_t handleClients::nfds = 0;
int handleClients::epollFd = -1;
int handleClients::caddr_fd = -1;
int last_client_fd = 0;

void newClient(int epollFd, int _server_fd, Server* server)
{
    try
    {
        int client_fd = acceptClient(_server_fd);
        if (client_fd <= 0)
            throw std::runtime_error("Error accepting connection");
        server->setClient(client_fd);
        addEpollInstance(epollFd, client_fd);
        out.str("");
        out << "New connection accepted [" << client_fd << "]";
        Announcer::info("Server {" + std::string(YELLOW) + server->getServerArgs().serverName + std::string(ER WHITE) + "}", out.str());
    }
    catch(const std::exception& e)
    {
        Announcer::error("Server", std::string(e.what()));
        throw std::runtime_error(e.what());
    }
}

int acceptClient(int serverFd)
{
    struct sockaddr_in caddr;
    int client_fd = -1;
    socklen_t addrlen = sizeof(caddr);
    if (last_client_fd > 1020)
        throw std::runtime_error("Error accepting connection: too many clients");
    else
    {
        client_fd = accept(serverFd, (struct sockaddr *)&caddr, &addrlen);
        if (client_fd < 0)
            throw std::runtime_error("Error accepting connection: accept failed");
        out.str("");
        out << client_fd;
        last_client_fd = client_fd;
        setNonBlocking(client_fd);
        return client_fd;
    }
}

std::map<int, Server*>::iterator getServer(int fd, std::map<int, Server*> servs)
{
    std::map<int, Server*>::iterator it;
    for (it = servs.begin(); it != servs.end(); it++)
        if (it->second->getClient(fd))
            return it;
    return it;
};

void handleClients::listen(std::map<int, Server*> servs)
{
    epollFd = createEpollInstance(servs);
    while (true)
    {
        nfds = epoll_wait(epollFd, events, MAX_EVENTS, -1);
        for (size_t i = 0; i < nfds; ++i)
        {
            caddr_fd = events[i].data.fd;
            serv = servs.find(caddr_fd);
            if(serv != servs.end())
            {
                try
                {
                    newClient(epollFd, caddr_fd, serv->second);
                    continue;
                }
                catch(const std::exception& e)
                {
                    std::cerr << e.what() << '\n';
                }
            }
            else
            {
                serv = getServer(caddr_fd, servs);
                if ((events[i].events & EPOLLIN))
                {
                    try
                    {
                        serv->second->communicate(&buffers, caddr_fd);
                    }
                    catch(const std::exception& e)
                    {
                        if (std::string("has problem with recv").compare(e.what()) == 0)
                        {
                            epoll_ctl(epollFd, EPOLL_CTL_DEL, caddr_fd, &events[i]);
                            buffers.erase(caddr_fd);
                            close(caddr_fd);
                        }
                    }
                }
				else if ((events[i].events & EPOLLOUT)) {
                    try
                    {
                        serv->second->sendResponse(&buffers, caddr_fd);
                    }
                    catch(const std::exception& e)
                    {
                        if (std::string("Disconnect").compare(e.what()) == 0)
                        {
                            epoll_ctl(epollFd, EPOLL_CTL_DEL, caddr_fd, &events[i]);
                            buffers.erase(caddr_fd);
                            close(caddr_fd);
                        }
                        Announcer::info(GREEN "Client" WHITE, e.what());
                    }
                }
                
                if ((events[i].events & EPOLLERR))
                {
                    out.str("");
                    out << "Error on socket [" << events[i].data.fd << "]" << std::endl;
                    Announcer::error("Webserver", out.str());
                    close(events[i].data.fd);
                    buffers.erase(events[i].data.fd);
                }
            }
        }
    }
    close(epollFd);
}

void handleClients::modifySocketEvents(int fd, uint32_t events)
{
    modifyEpollInstance(epollFd, fd, events);
}

int handleClients::getEpollFd()
{
    return epollFd;
}

