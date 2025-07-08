/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ServerConfig.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ansebast <ansebast@student.42luanda.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 09:12:21 by ansebast          #+#    #+#             */
/*   Updated: 2025/07/08 15:38:51 by ansebast         ###   ########.fr       */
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
		line = trim(line, ' ');
		line = trim(line, ';');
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
		else if (line.find("client_max_body_size") != std::string::npos) {
			server.clientMaxBodySize = getClientMaxBodySize(line);
		}
		else if (line.find("location /") != std::string::npos) {
			server.locations.push_back(getLocation(file, line));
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
	size_t maxValue;
	std::vector<std::string> temp = split(str, " ");
	std::vector<std::string> values = split(temp.at(1), "MB");
	std::stringstream ss(temp.at(0));
	
	ss >> maxValue;
	
	return maxValue;
}

bool ServerConfig::getAutoIndex(std::string &str)
{
	if (split(str, " ").at(1) == "on")
		return true;

	return false;
}

std::vector<std::string> ServerConfig::getAllowedMethods(std::string &str)
{
	std::vector<std::string> values = split(str, " ");
	std::vector<std::string> methods(values.begin() + 1, values.end());
	
	for (size_t i = 0; i < methods.size(); i++)
	{
		std::cout << "Method: " << methods.at(i) << "\n";
	}
	
	
	return methods;
}

std::map<int, std::string> ServerConfig::getErrorPages(std::string &str)
{
	std::map<int, std::string> test = {
		{404, str}
	};
	return test;
}

ServerConfig::LocationArgs ServerConfig::getLocation(std::ifstream &file, std::string &str)
{
	LocationArgs location;
	location = LocationArgs();
	
	location.path = split(str, " ").at(1);
	while (getline(file, str))
	{
		str = trim(str, ' ');
		str = trim(str, ';');
		if (str.find("root") != std::string::npos) {
			location.root = getRoot(str);
			std::cout << location.root << "\n";
		}
		else if (str.find("index") != std::string::npos) {
			location.index = getIndex(str);
			std::cout << location.index << "\n";
		}
		else if (str.find("autoindex") != std::string::npos) {
			location.autoindex = getAutoIndex(str);
		}
		else if (str.find("allowed_methods") != std::string::npos) {
			location.allowedMethods = getAllowedMethods(str);
		}
		else if (str.find("}") != std::string::npos) {
			break;
		}
	}
	
	return (location);
}

std::string ServerConfig::trim(std::string &str, const char delimiter)
{
	if (str.length() == 0)
		return "";
		
	size_t start = 0;
	size_t end = str.length() - 1;

	while (start < str.length() && str[start] == delimiter)
		start++;
	
	while ( end > start && str[end] == delimiter)
		end--;
	
	return str.substr(start, end - start + 1);
}
