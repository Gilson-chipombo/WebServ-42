/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgermano <dgermano@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 16:52:20 by dgermano          #+#    #+#             */
/*   Updated: 2025/08/07 13:38:52 by dgermano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/server.hpp"
#include "../includes/handleClients.hpp"

int Server::getServerFd(void){ return this->_server_fd;};
std::string Server::getPath(void){return path;};
ServerConfig::ServerArgs Server::getServerArgs(void) { return this->config;};
void Server::setStatus(int _status){ status = _status; };

int Server::getClient(int client)
{
    for (size_t i = 0; i < _client_fds.size(); i++)
        if(_client_fds[i] == client)
             return 1;
    return 0;
    
};

int Server::setClient(int client)
{
    for (size_t i = 0; i < _client_fds.size(); i++)
        if(_client_fds[i] == client)
             return 0;
    _client_fds.push_back(client);
    return 1;
    
};


void Server::run()
{
    if (listen(_server_fd, 10) < 0) {
        Announcer::error("Server", "Error in listen");
        return ;
    }
    out.str("");
    out << "Server running on port "  << _port;
    Announcer::success("Server", out.str());
}

void Server::initSocket() {
    
    int opt = 1;
    std::memset(&saddr, 0, sizeof(saddr));
    saddr.sin_family = AF_INET;
    saddr.sin_addr.s_addr = htonl(INADDR_ANY);
    saddr.sin_port = htons(_port);
    
    _server_fd = socket(saddr.sin_family, SOCK_STREAM, 0);
    if (_server_fd < 0)
    {
        Announcer::error("Server", "Creating socket server");
        return ; 
    }
    setNonBlocking(_server_fd);

    setsockopt(_server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    if (bind(_server_fd, (struct sockaddr*)&saddr, sizeof(saddr)) < 0) {
        Announcer::error("Server", "Binding fail");
        throw std::runtime_error("Fail to association of the port");
        return ;
    }
}


static void defineVhost(Server * serv)
{
    ServerConfig::ServerArgs configs = serv->getServerArgs();
    std::string line;
    std::string result;

    std::ifstream etci("/etc/hosts");
    if (!etci.is_open())
    {
        Announcer::warning("Server", "Virtual host not defined");
        return ;
    }
    while (getline(etci, line)) {
        result.append(line + "\n");
    }
    etci.close();

	out.str("");
	out << "127.0.0.1::" << configs.port << " " << configs.serverName + "\n";
    result.append(out.str());

    std::ofstream etc("/etc/hosts");
    if (!etc.is_open())
    {
        Announcer::warning("Server", "Could not write to /etc/hosts");
        return ;
    }
    etc << result;
    etc.close();
}

Server::Server(const ServerConfig::ServerArgs& config)
{
    this->config = config;
    this->_port = config.port;
    this->_server_fd = -1;
    this->_running = false;
	this->_badRequest = false;
	this->_epoll_fd = -1;
	this->_server_fd = -1;
    defineVhost(this);
}

static size_t getContentLength(std::string& content)
{
    size_t pos = content.find("Content-Length:"); 
    size_t value;
    if (pos != std::string::npos)
    {
        std::string sub = content.substr(pos);
        std::istringstream iss(sub);
        std::string label;
        iss >> label >> value;
        return value;
    }
    return 0;
}

static void getContentOfClient(std::map<int, std::string>* clientBuffers, int caddr_fd)
{
    char buffer[BUFFER_SIZE];

    ssize_t r_bytes = recv(caddr_fd, buffer, BUFFER_SIZE, 0);
    if (r_bytes > 0 )
        (*clientBuffers)[caddr_fd].append(buffer, r_bytes);
    else
    {
        if (r_bytes == 0)
            Announcer::info("Server", "Client disconnected");
        else
            Announcer::error("Server", "Error in recv");
        close(caddr_fd);
        clientBuffers->erase(caddr_fd);
        throw std::runtime_error("has problem with recv");
    }
}

void Server::communicate(std::map<int, std::string>* clientBuffers, int caddr_fd)
{
    try
    {
        getContentOfClient(clientBuffers, caddr_fd);
    }
    catch(const std::exception& e)
    {
        const char* msg = e.what();
        if (std::string(msg).compare("has problem with recv") != 0)
            Announcer::error("Server", msg);
        std::runtime_error(const_cast<char *>(msg));
    }
    std::string& content = (*clientBuffers)[caddr_fd];
	content = Utils::trim(content, " ");
    size_t header_end = content.find("\r\n\r\n");
    if (header_end != std::string::npos)
    {
        size_t total = header_end + 4 + getContentLength(content);
        if (content.length() >= total)
        {
            _badRequest = false;
			if (content == "\r\n\r\n") {
				_badRequest = true;
				generateHttpResponse(400);
			} else {
				 parseHttpRequest(content, caddr_fd);
            	responser[caddr_fd].response = generateHttpResponse(200);
			}
            handleClients::modifySocketEvents(caddr_fd, EPOLLIN | EPOLLOUT);
        }
    }
}

void Server::sendResponse(std::map<int, std::string>* clientBuffers, int caddr_fd)
{
	std::string response = responser[caddr_fd].response;
	size_t bytesToSend = response.length() - responser[caddr_fd].bytesSent;
	const char* dataToSend = response.c_str() + responser[caddr_fd].bytesSent;

	ssize_t sent = send(caddr_fd, dataToSend, bytesToSend, 0);
	if (sent <= 0)
	{
		clientBuffers->erase(caddr_fd);
		close(caddr_fd);
		responser[caddr_fd].headers.clear();
		throw std::runtime_error("Disconnect");
	}

	responser[caddr_fd].bytesSent += sent;
	
	if (responser[caddr_fd].bytesSent >= response.length()) {
		responser[caddr_fd].bytesSent = 0;
		
		handleClients::modifySocketEvents(caddr_fd, EPOLLIN);

		clientBuffers->erase(caddr_fd);
		_header.clear();

		if (!responser[caddr_fd].headers["Connection"].compare("close") || responser[caddr_fd].headers["Connection"].empty())
		{
			close(caddr_fd);
			responser[caddr_fd].headers.clear();
			throw std::runtime_error("Disconnect");
		}
	}
}

void Server::start()
{
    initSocket();
	run();
}

Server::~Server() {
	if (_epoll_fd != -1) close(_epoll_fd);
    if (_server_fd != -1) close(_server_fd);
}