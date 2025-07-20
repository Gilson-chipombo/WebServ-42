/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ServerConfig.hpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ansebast <ansebast@student.42luanda.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 09:12:21 by ansebast          #+#    #+#             */
/*   Updated: 2025/07/20 17:05:05 by ansebast         ###   ########.fr       */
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
		struct LocationArgs {
			std::string path;
			std::string root;
			std::string index;
			bool autoindex;
			std::vector<std::string> allowedMethods;

			LocationArgs();
		};

		struct ServerArgs
		{
			int port;
			std::string serverName;
			std::string root;
			std::string index;
			size_t clientMaxBodySize;
			std::vector<LocationArgs> locations;
			std::map<int, std::string> errorPages;
			
			ServerArgs();
		};
		void loadConfig(const std::string configFile);
		std::vector<ServerArgs> getAllServers();
		
	private:
		std::vector<ServerArgs> servers;
		
		std::string getRoot(std::string &str);
		std::string getIndex(std::string &str);
		bool getAutoIndex(std::string &str);
		std::vector<std::string> getAllowedMethods(std::string &str);
		LocationArgs getLocation(std::ifstream &file, std::string &str, ServerArgs& config);
		
};

bool parseServerLine(const std::string& line);
bool parsePortLine(const std::string& line, ServerConfig::ServerArgs& server);
bool parseServerNameLine(std::string &line, ServerConfig::ServerArgs& server);
bool parseRootLine(std::string &line, ServerConfig::ServerArgs& server);
bool parseErrorPagesLine(std::string &line, std::map<int, std::string> &serverErrorPages);
bool parseIndexLine(std::string& line, std::string& index);
bool parseMaxSizeLine(std::string& line, size_t& var);
bool parseLocation(std::ifstream &file, std::string &line, ServerConfig::ServerArgs& config);
# endif