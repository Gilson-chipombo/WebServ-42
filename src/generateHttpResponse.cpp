/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   generateHttpResponse.cpp                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ansebast <ansebast@student.42luanda.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 17:34:56 by gbravo-f          #+#    #+#             */
/*   Updated: 2025/07/18 01:10:49 by ansebast         ###   ########.fr       */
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
	
	std::sort(locs.begin(), locs.end(), [](const ServerConfig::LocationArgs& locA, const ServerConfig::LocationArgs& locB) {
		return locA.path.size() > locB.path.size();
	});
	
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

std::string Server::serveFile(std::string& filename, int& status)
{
	std::ifstream file;
	std::string notFoundPage = this->config.errorPages.at(404);
	std::stringstream buffer;
	std::stringstream ss;

	file.open(filename);
	if (!file.is_open()) {
		status = 404;
		filename = notFoundPage;
		file.open(filename);
	}
	Utils::print("filename: ", filename);
	buffer << file.rdbuf();
	file.close();
	ss << "HTTP/1.1 " << status << " " << status_messages.at(status) << "\r\n"
	<< "Content-Type: " << Utils::getContentType(filename) << "\r\n"
	<< "Content-Lenght: " << buffer.str().length() << "\r\n"
	<< "\r\n"
	<< buffer.str();

	return ss.str();
	
}

std::string Server::serveAutoIndexPage(std::string& dirPath, int& status)
{
	std::stringstream ss;
	std::stringstream buffer;
	DIR *d;
	struct dirent *dir;

	
	d = opendir(dirPath.c_str());
	buffer << "<html>"
	<< "<head><title>Index of " << path << "/</title></head>"
	<< "<body>"
	<< "<h1>Index of " << path << "</h1>"
	<< "<ul>";
	while ((dir = readdir(d)) != NULL){
		std::string name = dir->d_name;
		if (name == "." || name == "..")
			continue;
		buffer << "<li><a href=\"" << path << "/" << name << "\">" << name << "</a></li>";
	}
	buffer << "</ul></body></html>";
	
	closedir(d);
	ss << "HTTP/1.1 " << status << " " << status_messages.at(status) << "\r\n"
	<< "Content-Type: text/html\r\n"
	<< "Content-Lenght: " << buffer.str().length() << "\r\n"
	<< "\r\n"
	<< buffer.str();
	
	return ss.str();
}

std::string Server::generateHttpResponse (int status, const std::string& content)
{
    (void) content;
    std::ifstream file;
	ServerConfig::LocationArgs route = findLocationPath(path);
    
	int requestPos = path.find(route.path) + route.path.length();
	std::string request = path.substr(requestPos);
	std::string dirFileRequest = route.root + "/" + request;
	
	if (path == route.path) {
		std::string indexFile = route.root + "/" + route.index;
		if (Utils::checkTypePath(indexFile) == 1) {
			path = indexFile;
		} else {
			if (route.autoindex == true)
				return serveAutoIndexPage(dirFileRequest, status);
			else
				path = this->config.errorPages.at(403);
		}
	} else {
		path = dirFileRequest;
	}
	Utils::print("path: ", path);
    return serveFile(path, status);
}