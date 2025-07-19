/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validateConfig.cpp                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ansebast <ansebast@student.42luanda.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 09:12:21 by ansebast          #+#    #+#             */
/*   Updated: 2025/07/19 11:34:19 by ansebast         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "../includes/webserv.hpp"

bool parseServerLine(const std::string& line)
{
	std::string server;
	std::string brackets;
	std::stringstream ss(line);

	ss >> server;
	if (server != "server") {
		std::cerr << "Configuration file error in line: " << line << std::endl;
		return false;
	}

	ss >> brackets;
	if (brackets != "{" || !ss.eof()) {
		std::cerr << "Configuration file error in line: " << line << std::endl;
		return false;
	}
	return true;
}

bool parsePortLine(const std::string& line, ServerConfig::ServerArgs& server)
{
	std::stringstream ss(line);
	std::string listen;
	int port;
	std::string semicolon;

	ss >> listen;
	if (listen != "listen") {
		std::cerr << "Configuration file error in line: " << line << std::endl;
		return false;
	}

	ss >> port;
	if (ss.fail()) {
		std::cerr << "Configuration file error in line: " << line << std::endl;
		return false;
	}

	ss >> semicolon;
	if (semicolon != ";" || !ss.eof()) {
		std::cerr << "Configuration file error in line: " << line << std::endl;
		return false;
	}

	server.port = port;
	return true;
}