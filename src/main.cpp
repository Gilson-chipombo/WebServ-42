/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ansebast <ansebast@student.42luanda.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 09:12:21 by ansebast          #+#    #+#             */
/*   Updated: 2025/07/11 07:28:52 by ansebast         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "../includes/webserv.hpp"

int	main(int ac, char **av)
{
	Server server;
	
	if (ac != 2)
	{
		std::cerr << "Usage: ./webserv server_config/nameFile.conf" << std::endl;
		return 1;
	}
	server.config.loadConfig(av[1]);
	server.loadServer();
    return 0;
}