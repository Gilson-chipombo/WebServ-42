/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parseHttpRequest.cpp                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ansebast <ansebast@student.42luanda.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 20:03:09 by gbravo-f          #+#    #+#             */
/*   Updated: 2025/07/29 11:33:14 by ansebast         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/server.hpp"
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

void Server::parseHttpRequest(std::string buffer_client, int socket_fd)
{
    std::stringstream req_body(buffer_client);
    std::string line;
    std::vector<std::string> headers;
    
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
    if (!(pos == std::string::npos)) {
		queryString = path.substr(pos + 1);
		path = path.substr(0, pos);
		Announcer::debug("Path", path);
		Announcer::debug("queryString", queryString);
	}
    
    item >> http;
    _header[method] = path + " " + http;
    Announcer::info(method, _header[method]);
    
    for (std::vector<std::string>::iterator it = headers.begin() + 1; it != headers.end(); it++)
    {
        std::string line = *it;
        size_t pos = line.find(':');
        std::string key = line.substr(0, pos);
        std::string value = line.substr(pos + 1);
        _header[key] = Utils::trim(value, " ");
    }
    std::cout << GREEN << req_body.str() << ER << std::endl;
    if (method == "POST") {
		size_t headerEndPos = buffer_client.find("\r\n\r\n");
		if (headerEndPos != std::string::npos)
			postData = buffer_client.substr(headerEndPos + 4);
	}
    else if(method == "DELETE")
        handleDelete(this, path);
}