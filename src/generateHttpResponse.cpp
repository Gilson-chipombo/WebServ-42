/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   generateHttpResponse.cpp                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgermano <dgermano@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 17:34:56 by gbravo-f          #+#    #+#             */
/*   Updated: 2025/08/07 13:28:57 by dgermano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/server.hpp"

std::map<int, std::string> status_messages;

ServerConfig::LocationArgs Server::findLocationPath(std::string& pathRequest)
{
	std::vector<ServerConfig::LocationArgs> locs = this->config.locations;
	ServerConfig::LocationArgs standard = locs[0];
	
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

std::string Server::serveFile(std::string& filename, int statusCode, const ServerConfig::LocationArgs& route = ServerConfig::LocationArgs())
{
	if (route.isCgi) {
		return handleCgi(filename, const_cast<ServerConfig::LocationArgs&>(route));
	}

	status_messages[200] ="OK";
	status_messages[400] ="Bad Request";
	status_messages[403] ="Forbidden";
	status_messages[404] ="Not Found";
	status_messages[405] ="Method Not Allowed";
	status_messages[500] ="Internal Server Error";
	status_messages[413] ="Content Too Large";
	
	std::ifstream file;
	std::stringstream buffer;
	std::stringstream ss;

	file.open(filename.c_str());
	if (!file.is_open()) {
		return serveFile(this->config.errorPages.at(404), 404);
	}
	buffer << file.rdbuf();
	file.close();
	ss << "HTTP/1.1 " << statusCode << " " << status_messages.at(statusCode) << "\r\n"
	<< "Content-Type: " << Utils::getContentType(filename) << "\r\n"
	<< "Content-Length: " << buffer.str().length() << "\r\n"
	<< "Connection: keep-alive\r\n"
    << "Keep-Alive: timeout=120, max=100\r\n"
	<< "Connection: "; ss << ((!_header["Connection"].compare("close")) ? "close" : "keep-alive");  ss << "\r\n"
	<< "\r\n"
	<< buffer.str();

	return ss.str();
	
}

std::string Server::serveAutoIndexPage(std::string& dirPath, int statusCode)
{
	status_messages[200] ="OK";
	status_messages[400] ="Bad Request";
	status_messages[403] ="Forbidden";
	status_messages[404] ="Not Found";
	status_messages[405] ="Method Not Allowed";
	status_messages[500] ="Internal Server Error";
	status_messages[413] ="Content Too Large";

	std::stringstream ss;
	std::stringstream buffer;
	std::string bar = "";
	if (path[path.length() - 1] != '/')
		bar = "/";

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
		buffer << "<li><a href=\"" << path << bar << name << "\">" << name << "</a></li>";
	}
	buffer << "</ul></body></html>";
	closedir(d);
	
	ss << "HTTP/1.1 " << statusCode << " " << status_messages.at(statusCode) << "\r\n"
	<< "Content-Type: text/html\r\n"
	<< "Content-Length: " << buffer.str().length() << "\r\n"
    << "Connection: keep-alive" << "\r\n"
    << "Keep-Alive: timeout=60, max=100"
	<< "Host: " << config.serverName << "\r\n"
	<< "Connection: "; ss << ((!_header["Connection"].compare("close")) ? "close" : "keep-alive");  ss << "\r\n"
	<< "\r\n"
	<< buffer.str(); 
	
	return ss.str();
}

std::string Server::handleCgi(std::string& dirRequest, ServerConfig::LocationArgs& route)
{
	int outputPipe[2];
	int statusProcess = 0;
	int inputPipe[2];

	pid_t cpid;
	std::stringstream ss;

	struct stat statBuf;
	if (stat(dirRequest.c_str(), &statBuf) != 0)
		return serveFile(this->config.errorPages[404], 404);
	
	if (pipe(outputPipe) == -1)
		return serveFile(this->config.errorPages[500], 500);
	
	if (method == "POST" || method == "DELETE") {
		if (pipe(inputPipe) == -1)
			return serveFile(this->config.errorPages[500], 500);
	}
	
	std::string extension = dirRequest.substr(dirRequest.find_last_of('.'));
	std::string execPath = dirRequest;
	
	std::vector<std::string> envStrings;
	std::stringstream portStr;
	portStr << this->config.port;
	envStrings.push_back("GATEWAY_INTERFACE=CGI/1.1");
	envStrings.push_back("SCRIPT_FILENAME=" + execPath);
	envStrings.push_back("REQUEST_METHOD=" + method);
	envStrings.push_back("REQUEST_URI=" + path);
	envStrings.push_back("REDIRECT_STATUS=200");
	envStrings.push_back("HTTP_HOST=" + _header["Host"]);
	envStrings.push_back("SERVER_NAME=" + this->config.serverName);
	envStrings.push_back("SERVER_PORT=" + portStr.str());
	envStrings.push_back("HTTP_USER_AGENT=" + _header["User-Agent"]);
	envStrings.push_back("HTTP_ACCEPT=" + _header["Accept"]);
	envStrings.push_back("HTTP_COOKIE=" + _header["Cookie"]);
	std::stringstream canUpload;
	canUpload << this->config.uploadAuthorization;
	envStrings.push_back("UPLOAD_PATH=" + this->config.storageLocation + "/");
	envStrings.push_back("UPLOAD_AUTHORIZATION=" + canUpload.str());

	if (method == "POST" || method == "DELETE") {
		envStrings.push_back("CONTENT_TYPE=" + _header["Content-Type"]);
		envStrings.push_back("CONTENT_LENGTH=" + _header["Content-Length"]);
	} else {
		envStrings.push_back("QUERY_STRING=" + queryString);
	}
	
	std::vector<char *> envp;
	for (size_t i = 0; i < envStrings.size(); ++i) {
		char *str = new char[envStrings[i].length() + 1];
		std::strcpy(str, envStrings[i].c_str());
		envp.push_back(str);
	}
	envp.push_back(NULL);

	cpid = fork();
	if (cpid == -1) {
		return serveFile(this->config.errorPages[500], 500);
	}
	
	if (cpid == 0)
	{
		dup2(outputPipe[1], STDOUT_FILENO);
		close(outputPipe[0]);
		close(outputPipe[1]);

		if (method == "POST" || method == "DELETE") {
			dup2(inputPipe[0], STDIN_FILENO);
			close(inputPipe[0]);
			close(inputPipe[1]);
		}

		char *argv[] = {
			(char *)route.cgis[extension].c_str(),
			(char *)execPath.c_str(),
			NULL
		};

		execve(argv[0], argv, envp.data());
		kill(cpid, SIGKILL);
	}
	else {
		if (method == "POST" || method == "DELETE") {
			close(inputPipe[0]);
			ssize_t written = write(inputPipe[1], postData.c_str(), postData.length());
			if (written < 0) {
				close(inputPipe[1]);
				close(outputPipe[0]);
				kill(cpid, SIGKILL);
				waitpid(cpid, &statusProcess, 0);
				return serveFile(this->config.errorPages[500], 500);
			}
			close(inputPipe[1]);
		}
		
		close(outputPipe[1]);
		ssize_t bytesRead;
		char buffer[1024];
		size_t time = 0;
		bool processFinished = false;
		
		while (!processFinished) {
			bytesRead = read(outputPipe[0], buffer, sizeof(buffer));
			if (bytesRead > 0) {
				ss.write(buffer, bytesRead);
			} else if (bytesRead == 0) {
				pid_t result = waitpid(cpid, &statusProcess, WNOHANG);
				if (result > 0) {
					processFinished = true;
					break;
				}
			} else if (bytesRead < 0) {
				Announcer::error("CGI", "Error reading from pipe");
				kill(cpid, SIGKILL);
				waitpid(cpid, &statusProcess, 0);
				break;
			}

			if (time++  > 400000) {
				Announcer::error("CGI", "Timeout for CGI");
				kill(cpid, SIGKILL);
				waitpid(cpid, &statusProcess, 0);
				break;
			}

			pid_t result = waitpid(cpid, &statusProcess, WNOHANG);
			if (result > 0) {
				processFinished = true;
				while ((bytesRead = read(outputPipe[0], buffer, sizeof(buffer))) > 0) {
					ss.write(buffer, bytesRead);
				}
				break;
			}
		}

		close(outputPipe[0]);
	}

	for (size_t i = 0; i < envp.size() - 1; ++i) {
		delete[] envp[i];
	}

	std::string result = ss.str();
	if (statusProcess != 0) {
		return serveFile(this->config.errorPages[500], 500);
	}
	if (result.find("HTTP/1.1") == std::string::npos) {
		std::stringstream httpResponse;
		
		size_t headerEnd = result.find("\r\n\r\n");
		if (headerEnd == std::string::npos) {
			headerEnd = result.find("\n\n");
			if (headerEnd != std::string::npos) {
				headerEnd += 2;
			}
		} else {
			headerEnd += 4;
		}
		
		std::string body;
		std::string headers;
		
		if (headerEnd != std::string::npos) {
			headers = result.substr(0, headerEnd);
			body = result.substr(headerEnd);
		} else {
			body = result;
			headers = "";
		}
		
		httpResponse
		<< "HTTP/1.1 200 OK\r\n"
		<< "Connection: "; httpResponse << ((!_header["Connection"].compare("close")) ? "close" : "keep-alive" );  httpResponse << "\r\n"
		<< "Keep-Alive: timeout=60, max=100\r\n"
		<< "Host: " << config.serverName <<"\r\n";
		
		if (!headers.empty()) {
			httpResponse << headers;
			if (headers[headers.length() - 1] != '\n') {
				httpResponse << "\r\n";
			}
		}
		
		if (result.find("Content-Type") == std::string::npos && result.find("Content-type") == std::string::npos) {
			return serveFile(config.errorPages[500], 500);
		}
		
		if (result.find("Content-Length") == std::string::npos && result.find("Content-length") == std::string::npos) {
			httpResponse << "Content-Length: " << body.length() << "\r\n";
		}
		
		httpResponse << body;
		return httpResponse.str();
	}
	return result;
}

std::string Server::methodNotAllowed(ServerConfig::LocationArgs route)
{
	std::stringstream response;
	std::ifstream file;
	std::stringstream body;

	file.open(this->config.errorPages[405].c_str());
	if (!file.is_open()) {
		return serveFile(this->config.errorPages[500], 500);
	}
	body << file.rdbuf();
	file.close();
	
	response << "HTTP/1.1 405 Method Not Allowed\n"
	<< "Content-Type: text/html\n"
	<< "Content-Length: " << body.str().length() << "\n"
	<< "Connection: "; response << ((!_header["Connection"].compare("close")) ? "close" : "keep-alive");  response << "\r\n"
	<< "Keep-Alive: timeout=60, max=120\n"
	<< "Allow: " << route.getAllowedMethods() << "\n"
	<< "Host: " << config.serverName << "\r\n"
	<< "\n"
	<< body.str();

	return response.str();

}

bool hasMethod(const ServerConfig::LocationArgs& route, const std::string& sentMethod)
{
	for (size_t i = 0; i < route.allowedMethods.size(); i++) {
		if (sentMethod == route.allowedMethods[i])
			return true;
	}
	return false;
}

std::string redirectResponse(const ServerConfig::LocationArgs& route)
{
	status_messages[300] = "Multiple Choices";
	status_messages[301] = "Moved Permanently";
	status_messages[302] = "Found";
	status_messages[303] = "See Other";
	status_messages[304] = "Not Modified";
	status_messages[305] = "Use Proxy";
	status_messages[307] = "Temporary Redirect";
	status_messages[308] = "Permanent Redirect";
	std::stringstream response;

	response << "HTTP/1.1 " << route.redirectStatusCode << status_messages[route.redirectStatusCode] << "\r\n"
	<< "Location: " << route.redirectPath << "\r\n"
	<< "Content-Length: 0\r\n"
	<< "Content-Type: text/html\r\n\r\n";

	return response.str();
}

std::string Server::generateHttpResponse (int statusCode)
{
	path = Utils::urlDecode(path);
	ServerConfig::LocationArgs route = findLocationPath(path);
	size_t requestPos = path.find(route.path);
	std::string request = "";
	
	if (requestPos != std::string::npos) {
		requestPos += route.path.length();
		request = path.substr(requestPos);
	}
	std::string dirFileRequest = (request[0] != '/') ? route.root + "/" + request : route.root + request;

	if (http != "HTTP/1.1" || _badRequest) {
		return serveFile(this->config.errorPages[400], 400);
	}

	if (!hasMethod(route, method)) {
		return methodNotAllowed(route);
	}

	if ((method == "POST" || method == "DELETE") && (Utils::strToInt(_header["Content-Length"]) > this->config.clientMaxBodySize)) {
		return serveFile(this->config.errorPages[413], 413);
	}

	if (route.isRedirection) {
		return redirectResponse(route);
	}

	if (path == route.path) {
		std::string indexFile = route.root + "/" + route.index;
		if (Utils::checkTypePath(indexFile) == 1) {
			return serveFile(indexFile, statusCode, route);
		}
	}
	
	if (Utils::checkTypePath(dirFileRequest) == 0){
		if (route.autoindex)
			return serveAutoIndexPage(dirFileRequest, statusCode);
		return serveFile(this->config.errorPages[403], 403);
	}
	
	return serveFile(dirFileRequest, statusCode, route);
}