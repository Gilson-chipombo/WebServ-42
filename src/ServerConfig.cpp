/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ServerConfig.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ansebast <ansebast@student.42luanda.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 09:12:21 by ansebast          #+#    #+#             */
/*   Updated: 2025/07/24 16:56:33 by ansebast         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "../includes/webserv.hpp"
# include <cctype>

ServerConfig::LocationArgs::LocationArgs(): autoindex(false), isCgi(false), isRedirection(false), redirectStatusCode(302)
{
}

bool ServerConfig::ServerArgs::hasBaseLocation() const
{
	bool result = false;

	for (size_t i = 0; i < this->locations.size(); i++) {
		if (this->locations[i].path == "/")
			result = true;
	}
	return result;
}

std::string ServerConfig::LocationArgs::getAllowedMethods()
{
	std::string methods = "";
	size_t size = allowedMethods.size();

	for (size_t i = 0; i < size; i++) {
		methods.append(allowedMethods[i]);
		if (i != size - 1)
			methods.append(", ");
	}

	return methods;
}

void setDefaultRoot(ServerConfig::LocationArgs &loc, const ServerConfig::ServerArgs& config)
{
	loc.root = config.root;
}

ServerConfig::ServerArgs::ServerArgs()
{
	std::map<int, std::string> defaultErrorPages;
	defaultErrorPages[403] = "src/defaultErrorPages/forbidden_403.html";
	defaultErrorPages[404] = "src/defaultErrorPages/notfound_404.html";
	defaultErrorPages[405] = "src/defaultErrorPages/methodNotAllowd_405.html";
	defaultErrorPages[500] = "src/defaultErrorPages/internalErrorServer_500.html";
	defaultErrorPages[413] = "src/defaultErrorPages/contentTooLarge413.html";
	defaultErrorPages[400] = "src/defaultErrorPages/badrequest400.html";
	
	this->errorPages = defaultErrorPages;
	this->uploadAuthorization = false;
	this->port = -1;
	this->clientMaxBodySize = 1024;
}

bool ServerConfig::addServer(const ServerArgs& newServer)
{
	if (newServer.port == -1 || newServer.clientMaxBodySize == 0 || 
		newServer.serverName.empty() || newServer.root.empty() || 
		newServer.index.empty() || newServer.storageLocation.empty() ||
		newServer.locations.size() == 0
	) {
		Announcer::error("Server-Configuration", "Invalid Server Found");
		return false;
	}

	if (!newServer.hasBaseLocation()) {
		Announcer::error("Server-Configuration", "The server needs to have the base route");
		return false;
	}

	servers.push_back(newServer);
	return true;
}

void ServerConfig::loadConfig(const std::string configFile)
{
	std::ifstream file(configFile.c_str());
	std::string line;
	ServerArgs server;

	if (!file.good())
	{
		Announcer::error("Server-Configuration","Opening configuration file");
		return;
	}

	while (getline(file, line))
	{
		line = Utils::trim(line, " \t\n");
		if (line.compare(0, 1, "#") == 0 || line.empty()) {
			continue;
		}
		if (!parseServerLine(line)) {
			servers.clear();
			return;
		}
		server = ServerArgs();
		while (getline(file, line))
		{
			line = Utils::trim(line, " \t\n");
			if (line.compare(0, 1, "#") == 0 || line.empty()) {
				continue;
			}
			if (line.find("listen") != std::string::npos) {
				if (!parsePortLine(line, server.port)) {
					servers.clear();
					return;
				}
			}
			else if (line.find("server_name") != std::string::npos) {
				if (!parseServerNameLine(line, server.serverName)) {
					servers.clear();
					return;
				}
			}
			else if (line.find("root") != std::string::npos) {
				if (!parseRootLine(line, server.root)) {
					servers.clear();
					return;
				}
			}
			else if (line.find("index") != std::string::npos) {
				if (!parseIndexLine(line, server.index)) {
					servers.clear();
					return;
				}
			}
			else if (line.find("client_max_body_size") != std::string::npos) {
				if (!parseMaxSizeLine(line, server.clientMaxBodySize)) {
					servers.clear();
					return;
				}
			}
			else if (line.find("error_page") != std::string::npos) {
				if (!parseErrorPagesLine(line, server.errorPages)) {
					servers.clear();
					return;
				}
			}
			else if (line.find("upload") != std::string::npos) {
				if (!parseUploadLine(line, server)) {
					servers.clear();
					return;
				}
			}
			else if (line.find("location /") != std::string::npos) {
				if (!parseLocation(file, line, server)) {
					servers.clear();
					return;
				}
			}
			else if (line.find("}") != std::string::npos) {
				if (!parseClosedBlockLine(line)) {
					servers.clear();
					return;
				}
				if (!addServer(server)) {
					servers.clear();
					return;
				}
				break;
			}
			else {
				Announcer::error("Server-Configuration", "Configuration file error in line: " + line);
				servers.clear();
				return;
			}
		}
	}
}

std::vector<ServerConfig::ServerArgs> ServerConfig::getAllServers()
{
	return this->servers;
}