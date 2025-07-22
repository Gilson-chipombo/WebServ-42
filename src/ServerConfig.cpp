/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ServerConfig.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ansebast <ansebast@student.42luanda.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 09:12:21 by ansebast          #+#    #+#             */
/*   Updated: 2025/07/22 12:27:35 by ansebast         ###   ########.fr       */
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
		{404, "src/defaultErrorPages/notfound_404.html"},
		{403, "src/defaultErrorPages/forbidden_403.html"},
		{500, "src/defaultErrorPages/internalErrorServer_500.html"},
		{405, "src/defaultErrorPages/methodNotAllowd_405.html"}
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
		line = Utils::trim(line, " \t\n");
		if (line.compare(0, 1, "#") == 0 || line.empty()) {
			continue;
		}
		if (!parseServerLine(line))
			return;
		server = ServerArgs();
		while (getline(file, line))
		{
			line = Utils::trim(line, " \t\n");
			if (line.compare(0, 1, "#") == 0 || line.empty()) {
				continue;
			}
			if (line.find("listen") != std::string::npos) {
				if (!parsePortLine(line, server.port))
					return;
			}
			else if (line.find("server_name") != std::string::npos) {
				if (!parseServerNameLine(line, server.serverName))
					return;
			}
			else if (line.find("root") != std::string::npos) {
				if (!parseRootLine(line, server.root))
					return;
			}
			else if (line.find("index") != std::string::npos) {
				if (!parseIndexLine(line, server.index))
					return;
			}
			else if (line.find("client_max_body_size") != std::string::npos) {
				if (!parseMaxSizeLine(line, server.clientMaxBodySize))
					return;
			}
			else if (line.find("error_page") != std::string::npos) {
				if (!parseErrorPagesLine(line, server.errorPages))
					return;
			}
			else if (line.find("location /") != std::string::npos) {
				if (!parseLocation(file, line, server))
					return;
			}
			else if (line.find("}") != std::string::npos) {
				if (!parseClosedBlockLine(line))
					return;
				servers.push_back(server);
			}
		}
	}
}

std::vector<ServerConfig::ServerArgs> ServerConfig::getAllServers()
{
	return this->servers;
}