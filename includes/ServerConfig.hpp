/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ServerConfig.hpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ansebast <ansebast@student.42luanda.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 09:12:21 by ansebast          #+#    #+#             */
/*   Updated: 2025/07/23 16:22:39 by ansebast         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# ifndef SERVER_CONFIG_HPP
# define SERVER_CONFIG_HPP

# include <iostream>
# include <vector>
# include <map>
# include <list>

class ServerConfig
{
	public:
		struct LocationArgs
		{
			LocationArgs();
			bool hasMethod(const std::string& sentMethod);
			std::string getAllowedMethods();
			std::string path;
			std::string root;
			std::string index;
			bool autoindex;
			bool isCgi;
			bool isRedirection;
			std::string cgiExtension;
			std::string cgiPath;
			std::string redirectPath;
			int redirectStatusCode;
			std::vector<std::string> allowedMethods;
		};

		struct ServerArgs
		{
			ServerArgs();
			int port;
			std::string serverName;
			std::string root;
			std::string index;
			size_t clientMaxBodySize;
			bool uploadAuthorization;
			std::string storageLocation;
			std::vector<LocationArgs> locations;
			std::map<int, std::string> errorPages;
		};
		void loadConfig(const std::string configFile);
		std::vector<ServerArgs> getAllServers();
		
	private:
		std::vector<ServerArgs> servers;
};

bool parseServerLine(const std::string& line);
bool parsePortLine(const std::string& line, int& portVar);
bool parseServerNameLine(std::string &line, std::string& nameVar);
bool parseRootLine(std::string &line, std::string& rootVar);
bool parseErrorPagesLine(std::string &line, std::map<int, std::string> &serverErrorPages);
bool parseIndexLine(std::string& line, std::string& indexVar);
bool parseMaxSizeLine(std::string& line, size_t& var);
bool parseLocation(std::ifstream &file, std::string &line, ServerConfig::ServerArgs& config);
bool parseLocationPathLine(std::string &line, std::string& pathVar);
bool parseAutoindexLine(std::string& line, bool& autoindexVar);
bool parseAllowedMehtodsLine(std::string &line, std::vector<std::string>& allowedMethodsVar);
bool parseClosedBlockLine(const std::string& line);
bool parseUploadLine(std::string& line, ServerConfig::ServerArgs& server);
bool parseCgiExtensionLine(const std::string& line, std::string& extensionVar);
bool parseCgiPathLine(const std::string& line, std::string& pathVar);
bool parseRedirectLine(const std::string& line, ServerConfig::LocationArgs& location);
# endif