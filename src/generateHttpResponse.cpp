/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   generateHttpResponse.cpp                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ansebast <ansebast@student.42luanda.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 17:34:56 by gbravo-f          #+#    #+#             */
/*   Updated: 2025/07/13 12:40:54 by ansebast         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/server.hpp"

const std::map<int, std::string> status_messages = {
    {200, "OK"},
    {400, "Bad Request"},
    {403, "Forbidden"},
    {404, "Not Found"},
    {405, "Method Not Allowed"},
    {500, "Internal Server Error"}
};

//Locations Utils
ServerConfig::LocationArgs Server::findLocationPath(std::string& pathRequest)
{
	std::vector<ServerConfig::LocationArgs> locs = this->config.locations;
	ServerConfig::LocationArgs standard = ServerConfig::LocationArgs();
	
	size_t i = 0;
	while (i < locs.size()) {
		std::string locPath = locs.at(i).path;
		std::string newPath = pathRequest.substr(0, locPath.length());
		
		if (locPath == newPath) {
			standard = locs.at(i);
			if (locPath != "/")
			    break;
		}
		i++;
	}
	return standard;
}

std::string Server::generateHttpResponse (int status, const std::string& content)
{
    (void) content;
    std::stringstream  ss;
    std::ifstream file;
    std::stringstream buffer;
	std::string root = this->config.root;
	std::string index = this->config.index;
	std::string notFoundPage = this->config.errorPages.at(404);
	ServerConfig::LocationArgs route = findLocationPath(path);
    
	int requestPos = path.find(route.path) + route.path.length();
	std::string finalPath = route.root + path.substr(requestPos);
	
	if (path == "/")
		path = index;
	file.open(finalPath);
    
    if (!file.is_open()){
		status = 404;
		path = notFoundPage;
		file.open(path);
    }
	buffer << file.rdbuf();
	file.close();
    
    ss << "HTTP/1.1 " << status << " " << status_messages.at(status) << "\r\n"
    << "Content-Type: "<< Utils::getContentType(path) << "\r\n"
    << "Content-Length: " << buffer.str().length() << "\r\n"
    << "\r\n"
    << buffer.str();
    
    return ss.str();
}