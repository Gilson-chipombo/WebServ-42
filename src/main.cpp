/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgermano <dgermano@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 09:12:21 by ansebast          #+#    #+#             */
/*   Updated: 2025/07/23 08:54:15 by dgermano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "../includes/webserv.hpp"

int	main(int ac, char **av)
{	
	if (ac != 2)
	{
		Announcer::error("Webserv", "Usage: ./webserv server_config/nameFile.conf");
		return 1;
	}
	
	ServerConfig config;
	config.loadConfig(av[1]);
	std::vector<ServerConfig::ServerArgs> servers = config.getAllServers();
	std::map<int, Server*> servs;
	
	out << "Number Serves: " << servers.size();
	Announcer::info("Webserv", out.str());
	out.str("");
	
	for (size_t i = 0; i < servers.size(); i++){
		Server *server = new Server(servers[i]);
		server->start();
		servs[server->getServerFd()] = server;
	}
	handleClients(servs);
	
    return 0;
}