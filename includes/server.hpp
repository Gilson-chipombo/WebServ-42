/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbravo-f <gbravo-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 11:41:01 by dgermano          #+#    #+#             */
/*   Updated: 2025/07/17 17:27:54 by gbravo-f         ###   ########.fr       */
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
        int port;
        int server_fd;
        int epoll_fd;
        int nfds;
        bool running;
        
        std::string protocol;
        std::string method;
        std::string path;
        std::string body;
		std::map<std::string, std::string> headers;
        ServerConfig::ServerArgs config;
    
        void initSocket();
        void run();
        void handleClients();
		
    public:
        Server(const ServerConfig::ServerArgs& config);
        std::string generateHttpResponse (int status, const std::string& content);
        void  parseHttpRequest(std::string buffer_clint, int socket_id);
        ~Server();
        void parseMultipartFormData(const std::string& body, const std::string& boundary);
		void start();
        bool isFullRequest(const std::string &requestBuffer);
};
#endif

