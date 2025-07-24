/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   generateHttpResponse.cpp                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ansebast <ansebast@student.42luanda.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 17:34:56 by gbravo-f          #+#    #+#             */
/*   Updated: 2025/07/24 16:40:37 by ansebast         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/server.hpp"

std::map<int, std::string> status_messages;

ServerConfig::LocationArgs Server::findLocationPath(std::string& pathRequest)
{
	std::vector<ServerConfig::LocationArgs> locs = this->config.locations;
	ServerConfig::LocationArgs standard = ServerConfig::LocationArgs();
	standard.root = this->config.root;
	standard.index = this->config.index;
	standard.path = "/";
	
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
	status_messages[200] ="OK";
	status_messages[400] ="Bad Request";
	status_messages[403] ="Forbidden";
	status_messages[404] ="Not Found";
	status_messages[405] ="Method Not Allowed";
	status_messages[500] ="Internal Server Error";
	
	std::ifstream file;
	std::stringstream buffer;
	std::stringstream ss;

	file.open(filename.c_str());
	if (!file.is_open()) {
		return serveFile(this->config.errorPages.at(404), 404);
	}
	buffer << file.rdbuf();
	file.close();
	ss << "HTTP/1.1 " << status << " " << status_messages.at(status) << "\r\n"
	<< "Content-Type: " << Utils::getContentType(filename) << "\r\n"
	<< "Content-Length: " << buffer.str().length() << "\r\n"
	<< "Connection: keep-alive" << "\r\n"
    << "Keep-Alive: timeout=120, max=100"
    << "Host: webserver.com" << "\r\n"
	<< "\r\n"
	<< buffer.str();

	return ss.str();
	
}

std::string Server::serveAutoIndexPage(std::string& dirPath, int status)
{
	status_messages[200] ="OK";
	status_messages[400] ="Bad Request";
	status_messages[403] ="Forbidden";
	status_messages[404] ="Not Found";
	status_messages[405] ="Method Not Allowed";
	status_messages[500] ="Internal Server Error";

	std::stringstream ss;
	std::stringstream buffer;
	DIR *d;
	struct dirent *dir;
	
	d = opendir(dirPath.c_str());
	if (!d) {
		return serveFile(this->config.errorPages[404], 404);
	}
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
	<< "Content-Length: " << buffer.str().length() << "\r\n"
    << "Connection: keep-alive" << "\r\n"
    << "Keep-Alive: timeout=60, max=100"
	<< "Host: webserver.com" << "\r\n"
	<< "\r\n"
	<< buffer.str();
	
	return ss.str();
}

std::string Server::handleCgi(std::string& path)
{	
	int pipefd[2];
	pid_t cpid;
	std::stringstream ss;
	
	if (!Utils::isValidBinary(path.c_str()))
		return serveFile(this->config.errorPages[404], 404);

	if (pipe(pipefd) == -1)
		return serveFile(this->config.errorPages[500], 500);
	
	cpid = fork();
	if (cpid == -1)
		return serveFile(this->config.errorPages[500], 500);
	
	std::string execPath = (path[0] != '/') ? "./" + path : "." + path;
	if (cpid == 0) {
		dup2(pipefd[1], STDOUT_FILENO);
		close(pipefd[1]);
		close(pipefd[0]);
		
		char *argv[] = {
			(char *)execPath.c_str(),
			NULL
		};
		char *envp[] = {NULL};

		execve(argv[0], argv, envp);
		exit(1);
	} else {
		close(pipefd[1]);
		char buffer[4096];
		ssize_t bytesRead;
		
		while ((bytesRead = read(pipefd[0], buffer, sizeof(buffer))) > 0) {
			ss.write(buffer, bytesRead);
		}
		close(pipefd[0]);
	}

	return ss.str();
}

std::string Server::generateHttpResponse (int status, const std::string& content)
{
    (void) content;
	ServerConfig::LocationArgs route = findLocationPath(path);
    Utils::print("Requesicao: ", path);
	size_t requestPos = path.find(route.path) + route.path.length();
	std::string request = path.substr(requestPos);
	std::string dirFileRequest = (request[0] != '/') ? route.root + "/" + request : route.root + request;
	
	if (route.isCgi) {
		return handleCgi(dirFileRequest);
	}

	if (path == route.path) {
		std::string indexFile = route.root + "/" + route.index;
		if (Utils::checkTypePath(indexFile) == 1) {
			return serveFile(indexFile, status);
		}
	}
	
	if (Utils::checkTypePath(dirFileRequest) == 0){
		if (route.autoindex)
			return serveAutoIndexPage(dirFileRequest, status);
		return serveFile(this->config.errorPages[403], 403);
	}
	
	return serveFile(dirFileRequest, status);
}