/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parseHttpRequest.cpp                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbravo-f <gbravo-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 20:03:09 by gbravo-f          #+#    #+#             */
/*   Updated: 2025/07/24 16:15:36 by gbravo-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/server.hpp"
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

void Server::parseHttpRequest(std::string buffer_client, int socket_fd)
{
    (void)socket_fd;
    std::cout << YELLOW << buffer_client << ER << std::endl;
    std::stringstream req_body(buffer_client);
    std::string line;
    std::vector<std::string> headers;
    std::map<std::string, std::string> _header;
    
    while (true)
    {
        std::getline(req_body, line);
        if (line.length() == 1 || req_body.eof()) break;
        headers.push_back(line);
    }
    
    std::stringstream item(headers[0]);
    item >> method;
    if (method != "GET" && method != "POST" && method != "DELETE")
    {
        std::string response = generateHttpResponse(405, "content");
        send(socket_fd, response.c_str(), response.length() , MSG_DONTWAIT);
        close(socket_fd);
    }
    
    item >> path;
    size_t pos = path.find("?");
    if (!(pos == std::string::npos)) path = path.substr(0, pos);
    
    item >> http;
    _header[method] = path + " " + http;
    
    for (std::vector<std::string>::iterator it = headers.begin() + 1; it != headers.end(); it++)
    {
        std::string line = *it;
        size_t pos = line.find(':');
        std::string key = line.substr(0, pos);
        std::string value = line.substr(pos + 1);
        _header[key] = value;
        std::cout << GREEN << *it << std::endl;
    }
        std::cout << GREEN << req_body.str() << ER << std::endl;
    if (method == "POST")
        handlePost(&req_body, this, _header["Content-Type"], buffer_client);
    
}