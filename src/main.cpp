/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgermano <dgermano@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 09:12:21 by ansebast          #+#    #+#             */
/*   Updated: 2025/08/07 11:29:55 by dgermano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "../includes/webserv.hpp"
# include "../includes/handleClients.hpp"

int	main(int ac, char **av)
{	
	if (ac > 2)
	{
		Announcer::error("Webserv", "Usage: ./webserv [server_config/nameFile.conf]");
		return 1;
	}
	std::string file = ac == 2 ? av[1] : "server_config/webserv.conf";
	ServerConfig config;
	config.loadConfig(file);
	std::vector<ServerConfig::ServerArgs> servers = config.getAllServers();
	std::map<int, Server*> servs;
	
	for (size_t i = 0; i < servers.size(); i++)
	{
		Server* server = new Server(servers[i]);
		try
		{
			server->start();
		}
		catch(const std::exception& e)
		{
			if (i + 1 == servers.size())
			{
				for (std::map<int, Server*>::iterator it = servs.begin(); it != servs.end(); ++it) {
					delete it->second;
				}
				delete server;
				Announcer::error( RED "FATAL ERROR" WHITE, e.what());
				return 1;
			}
		}
		servs[server->getServerFd()] = server;
	}
	
	if (servers.size() != 0)
		handleClients::listen(servs);
	
    return 0;
}