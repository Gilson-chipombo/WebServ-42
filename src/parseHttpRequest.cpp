/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parseHttpRequest.cpp                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgermano <dgermano@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 20:03:09 by gbravo-f          #+#    #+#             */
/*   Updated: 2025/08/07 13:36:39 by dgermano         ###   ########.fr       */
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
    std::string rest;
    std::vector<std::string> headers;
    
    while (true)
    {
        std::getline(req_body, line);
        if (line.length() == 1 || req_body.eof()) break;
        headers.push_back(line);
    }
    
    std::stringstream item(headers[0]);
    item >> method;
    
    item >> path;
    size_t pos = path.find("?");
    if (!(pos == std::string::npos)) {
		queryString = path.substr(pos + 1);
		path = path.substr(0, pos);
	}
    
    item >> http;
	item >> rest;
	if (!rest.empty())
		_badRequest = true;

    responser[socket_fd].headers[method] = path + " " + http;
    Announcer::info(method, responser[socket_fd].headers[method]);
    
    for (std::vector<std::string>::iterator it = headers.begin() + 1; it != headers.end(); it++)
    {
        std::string line = *it;
        size_t pos = line.find(':');
        std::string key =line.substr(0, pos);
		key =  Utils::trim(key, "\n \t\r");
        std::string value = line.substr(pos + 1);
		value = Utils::trim(value, "\n \t\r");
        responser[socket_fd].headers[key] = Utils::trim(value, " ");
    }
    // std::cout << GREEN << req_body.str() << ER << std::endl;
    if (method == "POST" || method == "DELETE") {
		size_t headerEndPos = buffer_client.find("\r\n\r\n");
		if (headerEndPos != std::string::npos)
			postData = buffer_client.substr(headerEndPos + 4);
	}
    _header = responser[socket_fd].headers;
}