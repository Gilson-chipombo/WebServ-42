/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ServerConfig.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ansebast <ansebast@student.42luanda.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 09:12:21 by ansebast          #+#    #+#             */
/*   Updated: 2025/07/08 08:29:37 by ansebast         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "../includes/webserv.hpp"
# include <cctype>

void ServerConfig::loadConfig(const std::string configFile)
{
	std::ifstream file(configFile);
	std::string line;
	ServerArgs server;

	if (!file.good())
	{
		std::cerr << "Error opening configuration file\n";
		return;
	}

	while (getline(file, line))
	{
		if (line.find("server {") != std::string::npos) {
			server = ServerArgs();
		}
		else if (line.find("listen") != std::string::npos) {
			server.port = getPort(line);
			std::cout << server.port << "\n";
		}
		else if (line.find("server_name") != std::string::npos) {
			server.serverName = getServerName(line);
			std::cout << server.serverName << "\n";
		}
		else if (line.find("root") != std::string::npos) {
			server.root = getRoot(line);
			std::cout << server.root << "\n";
		}
		else if (line.find("index") != std::string::npos) {
			server.index = getIndex(line);
			std::cout << server.index << "\n";
		}
		else if (line.find("}") != std::string::npos) {
			servers.push_back(server);
		}
	}
}

int ServerConfig::getPort(std::string &str)
{
	int port;
	std::vector<std::string> values = split(str, " ");
	std::stringstream ss(values.at(1));

	ss >> port;

	return (port);
}

std::string ServerConfig::getServerName(std::string &str)
{
	std::vector<std::string> values = split(str, " ");
	
	return values.at(1);
}

std::string ServerConfig::getRoot(std::string &str)
{
	std::vector<std::string> values = split(str, " ");
	
	return values.at(1);
}

std::string ServerConfig::getIndex(std::string &str)
{
	std::vector<std::string> values = split(str, " ");
	
	return values.at(1);
}

std::string ServerConfig::getPath(std::string &str)
{
	return str;
}

size_t ServerConfig::getClientMaxBodySize(std::string &str)
{
	(void)str;
	return 0;
}

int ServerConfig::getAutoIndex(std::string &str)
{
	(void)str;
	return 0;
}

std::vector<std::string> ServerConfig::getAllowedMethods(std::string &str)
{
	std::vector<std::string> test = {str};
	return test;
}

std::map<int, std::string> ServerConfig::getErrorPages(std::string &str)
{
	std::map<int, std::string> test = {
		{404, str}
	};
	return test;
}

std::vector<ServerConfig::LocationArgs> ServerConfig::getLocations(std::string &str)
{
	(void) str;
	LocationArgs locations;
	
	locations = LocationArgs();
	std::vector<LocationArgs> test = {locations};
	return (test);
}

std::string ServerConfig::trim(std::string &str)
{
	size_t start;
	size_t end;
	for (start = 0; start < str.length() && std::isspace(str.at(start)); start++);
	
	for (end = str.length() - 1; end > start && std::isspace(str.at(end)); end--);
	
	return str.substr(start, end - start + 1);
}
