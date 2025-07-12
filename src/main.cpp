/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ansebast <ansebast@student.42luanda.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 09:12:21 by ansebast          #+#    #+#             */
/*   Updated: 2025/07/12 16:12:55 by ansebast         ###   ########.fr       */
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
	std::vector<Server*> runningServers;
	std::vector<std::thread> threads;
	
	std::cout << "Number Serves: " << servers.size() << std::endl;

	for (size_t i = 0; i < servers.size(); i++){
		Server *server = new Server(servers[i]);
		runningServers.push_back(server);
		threads.push_back(std::thread(&Server::start, server));
	}

	for (size_t i = 0; i < threads.size(); i++) {
		if (threads[i].joinable()) {
			threads[i].join();
		}
	}
	
    return 0;
}