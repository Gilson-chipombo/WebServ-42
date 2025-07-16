/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ServerConfig.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ansebast <ansebast@student.42luanda.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 09:12:21 by ansebast          #+#    #+#             */
/*   Updated: 2025/07/16 12:03:21 by ansebast         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "../includes/webserv.hpp"
# include <cctype>

ServerConfig::LocationArgs::LocationArgs(): autoindex(false)
{
}

void setDefaultRoot(ServerConfig::LocationArgs &loc, const ServerConfig::ServerArgs& config)
{
	loc.root = config.root;
}

ServerConfig::ServerArgs::ServerArgs()
{
	std::map<int, std::string> defaultErrorPages = {
		{404, "/home/ansebast/Documents/commomcore/webserv/src/defaultErrorPages/notfound_404.html"},
		{403, "/home/ansebast/Documents/commomcore/webserv/src/defaultErrorPages/forbidden_403.html"},
		{500, "/home/ansebast/Documents/commomcore/webserv/src/defaultErrorPages/internalErrorServer_500.html"},
		{405, "/home/ansebast/Documents/commomcore/webserv/src/defaultErrorPages/methodNotAllowd_405.html"}
	};
	this->errorPages = defaultErrorPages;
}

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
		line = Utils::trim(line, ' ');
		line = Utils::trim(line, ';');
		line = Utils::trim(line, '\t');
		if (line.find("server {") != std::string::npos) {
			server = ServerArgs();
		}
		else if (line.find("listen") != std::string::npos) {
			server.port = getPort(line);
		}
		else if (line.find("server_name") != std::string::npos) {
			server.serverName = getServerName(line);
		}
		else if (line.find("root") != std::string::npos) {
			server.root = getRoot(line);
		}
		else if (line.find("index") != std::string::npos) {
			server.index = getIndex(line);
		}
		else if (line.find("client_max_body_size") != std::string::npos) {
			server.clientMaxBodySize = getClientMaxBodySize(line);
		}
		else if (line.find("error_page") != std::string::npos) {
			setErrorPage(line, server.errorPages);
		}
		else if (line.find("location /") != std::string::npos) {
			server.locations.push_back(getLocation(file, line, server));
		}
		else if (line.find("}") != std::string::npos) {
			servers.push_back(server);
		}
	}
}

int ServerConfig::getPort(std::string &str)
{
	int port;
	std::vector<std::string> values = Utils::split(str, " ");
	std::stringstream ss(values.at(1));

	ss >> port;

	return (port);
}

std::string ServerConfig::getServerName(std::string &str)
{
	std::vector<std::string> values = Utils::split(str, " ");
	
	return values.at(1);
}

std::string ServerConfig::getRoot(std::string &str)
{
	std::vector<std::string> values = Utils::split(str, " ");
	
	return values.at(1);
}

std::string ServerConfig::getIndex(std::string &str)
{
	std::string index;
	std::vector<std::string> values = Utils::split(str, " ");
	
	if (values.at(0) == "index")
		index = values.at(1);
	
	return index;
}

std::string ServerConfig::getPath(std::string &str)
{
	return str;
}

size_t ServerConfig::getClientMaxBodySize(std::string &str)
{
	size_t maxValue;
	std::vector<std::string> temp = Utils::split(str, " ");
	std::vector<std::string> values = Utils::split(temp.at(1), "MB");
	std::stringstream ss(values.at(0));
	
	ss >> maxValue;
	
	return maxValue;
}

bool ServerConfig::getAutoIndex(std::string &str)
{
	if (Utils::split(str, " ").at(1) == "on")
		return true;

	return false;
}

std::vector<std::string> ServerConfig::getAllowedMethods(std::string &str)
{
	std::vector<std::string> values = Utils::split(str, " ");
	std::vector<std::string> methods(values.begin() + 1, values.end());
	
	return methods;
}

void ServerConfig::setErrorPage(std::string &str, std::map<int, std::string> &serverErrorPages)
{
	int errorCode;
	
	std::vector<std::string> values = Utils::split(str, " ");
	std::stringstream ss(values[1]);
	
	ss >> errorCode;
	serverErrorPages[errorCode] = values[2];
}

ServerConfig::LocationArgs ServerConfig::getLocation(std::ifstream &file, std::string &str, ServerArgs& config)
{
	LocationArgs location;
	location = LocationArgs();
	setDefaultRoot(location, config);
	
	location.path = Utils::split(str, " ").at(1);
	while (getline(file, str))
	{
		str = Utils::trim(str, ' ');
		str = Utils::trim(str, ';');
		str = Utils::trim(str, '\t');
		if (str.find("root") != std::string::npos) {
			location.root = getRoot(str);
		}
		else if (str.find("index") != std::string::npos) {
			location.index = getIndex(str);
			if (location.index.empty())
				location.index = config.index;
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

std::vector<ServerConfig::ServerArgs> ServerConfig::getAllServers()
{
	return this->servers;
}