/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   webserv.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbravo-f <gbravo-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 09:11:37 by ansebast          #+#    #+#             */
/*   Updated: 2025/07/16 09:44:44 by gbravo-f         ###   ########.fr       */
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
#include <string>
#include <sys/epoll.h>
#include "server.hpp"
#include "ServerConfig.hpp"
#include <sstream>
#include <fstream>
#include <map>
#include <thread>
#include "Utils.hpp"

void setNonBlocking(int fd);
void parseHttpRequest(std::string buffer_clint);
std::string generateHttpResponse (int status, const std::string& content);

# endif