/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgermano <dgermano@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 09:12:21 by ansebast          #+#    #+#             */
/*   Updated: 2025/07/21 10:54:46 by dgermano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "../includes/webserv.hpp"

int	main(int ac, char **av)
{	
	if (ac != 2)
	{
		std::cerr << "Usage: ./webserv server_config/nameFile.conf" << std::endl;
		return 1;
	}
	
	ServerConfig config;
	config.loadConfig(av[1]);
	std::vector<ServerConfig::ServerArgs> servers = config.getAllServers();
	std::map<int, Server*> servs;
	
	std::cout << "Number Serves: " << servers.size() << std::endl;

	for (size_t i = 0; i < servers.size(); i++){
		Server *server = new Server(servers[i]);
		server->start();
		servs[server->getServerFd()] = server;
	}
	handleClients(servs);

	// for (size_t i = 0; i < threads.size(); i++) {
	// 	if (threads[i].joinable()) {
	// 		threads[i].join();
	// 	}
	// }
	
    return 0;
}