/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   generateHttpResponse.cpp                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbravo-f <gbravo-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 17:34:56 by gbravo-f          #+#    #+#             */
/*   Updated: 2025/07/16 16:42:43 by gbravo-f         ###   ########.fr       */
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

std::string Server::generateHttpResponse (int status, const std::string& content){
    std::stringstream  ss;
    std::ifstream file;
    std::stringstream buffer;
	std::string root = this->config.root;
	std::string index = this->config.index;
	std::string notFoundPage = this->config.errorPages.at(404);
        
    (void) content;
	if (path == "/")
		path = index;
	file.open(root + path);
    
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
    << "Host: webserver.com" << "\r\n"
    << "\r\n"
    << buffer.str();
    
    return ss.str();
}