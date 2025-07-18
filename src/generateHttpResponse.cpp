/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   generateHttpResponse.cpp                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ansebast <ansebast@student.42luanda.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 17:34:56 by gbravo-f          #+#    #+#             */
/*   Updated: 2025/07/18 13:31:04 by ansebast         ###   ########.fr       */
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
		std::string locPath = locs[i].path;

		if (pathRequest.length() < locPath.length()) {
			i++;
			continue;
		}
		
		if (pathRequest.compare(0, locPath.length(), locPath) == 0) {
			if (pathRequest.length() == locPath.length() || pathRequest[locPath.length()] == '/'){
				if (locPath.length() > standard.path.length()) {
					standard = locs[i];
				}	
			}
		}
		i++;
	}
	return standard;
}

std::string Server::serveFile(std::string& filename, int status)
{
	std::ifstream file;
	std::stringstream buffer;
	std::stringstream ss;

	file.open(filename);
	if (!file.is_open()) {
		return serveFile(this->config.errorPages.at(404), 404);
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

std::string Server::serveAutoIndexPage(std::string& dirPath, int status)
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
    
	size_t requestPos = path.find(route.path) + route.path.length();
	std::string request = path.substr(requestPos);
	
	std::string dirFileRequest = route.root;
	if (request[0] != '/')
		dirFileRequest +=  "/" + request;
	else
		dirFileRequest += request;
		
	
	if (path == route.path) {
		std::string indexFile = route.root + "/" + route.index;
		if (Utils::checkTypePath(indexFile) == 1) {
			return serveFile(indexFile, status);
		} else {
			if (route.autoindex == true)
				return serveAutoIndexPage(dirFileRequest, status);
			else
				return serveFile(this->config.errorPages.at(403), 403);
		}
	} else {
		if (Utils::checkTypePath(dirFileRequest) == 0){
			if (route.autoindex == true)
				return serveAutoIndexPage(dirFileRequest, status);
			else
				return serveFile(this->config.errorPages.at(403), 403);
		}
	}
	
	return serveFile(dirFileRequest, status);
}