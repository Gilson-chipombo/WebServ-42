/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ansebast <ansebast@student.42luanda.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 11:41:01 by dgermano          #+#    #+#             */
/*   Updated: 2025/07/29 10:10:18 by ansebast         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SERVER_HPP
#define SERVER_HPP
#define BUFFER_SIZE 8192
#define MB100 100000000
#define MAX_EVENTS 32

#include "webserv.hpp"
#include "ServerConfig.hpp"
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>

class ServerConfig;

class Server {
    private:
        struct sockaddr_in saddr;
        std::vector<int> _client_fds;
        int _port;
        int _server_fd;
        int _epoll_fd;
        int nfds;
        int status;
        bool _running;
        bool _badRequest;
        std::string method;
        std::string path;
        std::string queryString;
        std::string postData;
        std::string http;
		ServerConfig::ServerArgs config;
		std::map<std::string, std::string> _header;
    
        void initSocket();
        void run();
        void handleClients();
		
    public:
        Server(const ServerConfig::ServerArgs& config);
        std::string generateHttpResponse (int status);
        void  parseHttpRequest(std::string buffer_clint, int socket_id);
        int getServerFd(void);
        void setStatus(int _status);
        int getClient(int client);
        int setClient(int client);
        ServerConfig::ServerArgs getServerArgs(void);
        std::string getPath(void);
        ~Server();
		void communicate(std::map<int, std::string>* clientBuffers, int caddr_fd);
		void start();
		ServerConfig::LocationArgs findLocationPath(std::string& path);
		std::string serveFile(std::string& filename, int status, const ServerConfig::LocationArgs& route);
		std::string serveAutoIndexPage(std::string& dir, int status);
		std::string handleCgi(std::string& dirRequest, ServerConfig::LocationArgs& route);
		std::string methodNotAllowed(ServerConfig::LocationArgs route);
};
#endif

