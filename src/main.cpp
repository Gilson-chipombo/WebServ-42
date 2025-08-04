/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ansebast <ansebast@student.42luanda.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 09:12:21 by ansebast          #+#    #+#             */
/*   Updated: 2025/07/24 16:55:01 by ansebast         ###   ########.fr       */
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
	
	for (size_t i = 0; i < servers.size(); i++){
		Server *server = new Server(servers[i]);
		try {
			server->start();
			servs[server->getServerFd()] = server;
		} catch (std::exception &e) {
			Announcer::error("Server", e.what());
			delete server;
			if (i + 1 == servers.size() && servs.empty())
			{
				Announcer::error("Server", "There is no server avaliable. Stopping Server");
				return 1;
			}
		}
	}
	if (servers.size() != 0)
		handleClients(servs);
	
    return 0;
}