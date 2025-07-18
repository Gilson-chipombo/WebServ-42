/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ansebast <ansebast@student.42luanda.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 11:41:01 by dgermano          #+#    #+#             */
/*   Updated: 2025/07/17 23:38:54 by ansebast         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SERVER_HPP
#define SERVER_HPP
#define BUFFER_SIZE 1000000
#define MAX_EVENTS 32

#include "webserv.hpp"
#include "ServerConfig.hpp"

class ServerConfig;

class Server {
    private:
        struct sockaddr_in saddr;
        struct epoll_event events[MAX_EVENTS];
        std::vector<int> _client_fds;
        int _port;
        int _server_fd;
        int _epoll_fd;
        int nfds;
        bool _running;
        std::string method;
        std::string path;
		ServerConfig::ServerArgs config;
    
        void initSocket();
        void run();
        void handleClients();
		
    public:
        Server(const ServerConfig::ServerArgs& config);
        std::string generateHttpResponse (int status, const std::string& content);
        void  parseHttpRequest(std::string buffer_clint, int socket_id);
        ~Server();
		
		void start();
		ServerConfig::LocationArgs findLocationPath(std::string& path);
		std::string serveFile(std::string& filename, int& status);
		std::string serveAutoIndexPage(std::string& dir, int& status);
};
#endif

