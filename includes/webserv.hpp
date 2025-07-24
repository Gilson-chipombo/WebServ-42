/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   webserv.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ansebast <ansebast@student.42luanda.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 09:11:37 by ansebast          #+#    #+#             */
/*   Updated: 2025/07/24 16:53:53 by ansebast         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */



#ifndef WEBSERV_HPP
#define WEBSERV_HPP
#define WHITE "\033[1;37m"
#define RED "\033[1;31m"
#define GREEN "\033[1;32m"
#define YELLOW "\033[1;33m"
#define ER "\033[0m"

#include <cstring>
#include <iostream>
#include <cstdlib>
#include <unistd.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <errno.h>
#include <vector>
#include <poll.h>
#include <sys/epoll.h>
#include "server.hpp"
#include "ServerConfig.hpp"
#include <sstream>
#include <fstream>
#include <map>
#include "Utils.hpp"
#include "../includes/server.hpp"
#include "announcer.hpp"

class Server;
extern std::ostringstream out;

void setNonBlocking(int fd);
void parseHttpRequest(std::string buffer_clint);
std::string generateHttpResponse (int status, const std::string& content);
void handleClients(std::map<int, Server*> servs);
int acceptClient(int serverFd);
int createEpollInstance( std::map<int, Server*> servs);
void addEpollInstance(int epollFd, int addToFd);
void handlePost(std::stringstream* requisition, Server * serv, std::string ctLine, std::string buffer_client);
void handleDelete(Server * serv, std::string path);

# endif