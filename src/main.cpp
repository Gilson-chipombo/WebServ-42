/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ansebast <ansebast@student.42luanda.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 09:12:21 by ansebast          #+#    #+#             */
/*   Updated: 2025/07/08 08:28:15 by ansebast         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "../includes/webserv.hpp"

int	main(int ac, char **av)
{
	ServerConfig config;
	
	if (ac != 2)
	{
		std::cerr << "Usage: ./webserv server_config/nameFile.conf" << std::endl;
		return 1;
	}
	config.loadConfig(av[1]);
	return (0);
	std::cout << "Iniciando o projecto\n";
	Server server(8080);
    return 0;
}