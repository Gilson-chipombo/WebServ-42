/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validateConfig.cpp                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ansebast <ansebast@student.42luanda.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 09:12:21 by ansebast          #+#    #+#             */
/*   Updated: 2025/07/20 17:08:39 by ansebast         ###   ########.fr       */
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

bool parseServerNameLine(std::string &line, ServerConfig::ServerArgs& server)
{
	Utils::removeCharEnd(line, ';');
	std::stringstream ss(line);
	std::string key;
	std::string value;
	
	ss >> key;
	if (key != "server_name") {
		std::cerr << "Configuration file error in line: " << line << std::endl;
		return false;
	}

	ss >> value;
	if (!Utils::isWord(value) || !ss.eof()) {
		std::cerr << "Configuration file error in line: " << line << std::endl;
		return false;
	}
	server.serverName = value;
	
	return true;
}

bool parseRootLine(std::string &line, ServerConfig::ServerArgs& server)
{
	Utils::removeCharEnd(line, ';');
	std::stringstream ss(line);
	std::string key;
	std::string value;
	
	ss >> key;
	if (key != "root") {
		std::cerr << "Configuration file error in line: " << line << std::endl;
		return false;
	}

	ss >> value;
	if (Utils::checkTypePath(value) != 0 || !Utils::isValidPath(value.c_str()) || !ss.eof()) {
		std::cerr << "Configuration file error in line: " << line << std::endl;
		return false;
	}
	server.root = value;
	
	return true;
}

bool parseErrorPagesLine(std::string &line, std::map<int, std::string> &serverErrorPages)
{
	Utils::removeCharEnd(line, ';');
	std::stringstream ss(line);
	std::string directive;
	int statusCode;
	std::string file;
	
	ss >> directive;
	if (directive != "error_page") {
		std::cerr << "Configuration file error in line: " << line << std::endl;
		return false;
	}
	
	ss >> statusCode;
	if (ss.fail()) {
		std::cerr << "Configuration file error in line: " << line << std::endl;
		return false;
	}

	ss >> file;
	if (Utils::checkTypePath(file) != 1 || !Utils::isValidFile(file.c_str()) || !ss.eof()) {
		std::cerr << "Configuration file error in line: " << line << std::endl;
		return false;
	}
	serverErrorPages[statusCode] = file;
	
	return true;
}

bool parseIndexLine(std::string& line, std::string& index)
{
	Utils::removeCharEnd(line, ';');
	std::stringstream ss(line);
	std::string key;
	std::string value;

	ss >> key;
	if (key != "index") {
		std::cerr << "Configuration file error in line: " << line << std::endl;
		return false;
	}

	ss >> value;
	if (!ss.eof()) {
		std::cerr << "Configuration file error in line: " << line << std::endl;
		return false;
	}
	index = value;

	return true;
}

bool parseMaxSizeLine(std::string& line, size_t& var)
{
	Utils::removeCharEnd(line, ';');
	std::stringstream ss(line);
	std::string directive;
	size_t value;

	ss >> directive;
	if (directive != "client_max_body_size") {
		std::cerr << "Configuration file error in line: " << line << std::endl;
		return false;
	}

	ss >> value;
	if (ss.fail() || !ss.eof()) {
		std::cerr << "Configuration file error in line: " << line << std::endl;
		return false;
	}
	var = value;

	return true;
}

bool parseLocation(std::ifstream &file, std::string &line, ServerConfig::ServerArgs& config)
{
	(void)file;
	std::string directive;
	std::string value;
	std::string brackets;
	ServerConfig::LocationArgs location = ServerConfig::LocationArgs();
	location.root = config.root;

	std::stringstream ss(line);
	
	ss >> directive;
	if (directive != "location") {
		std::cerr << "Configuration file error in line: " << line << std::endl;
		return false;
	}

	ss >> value;
	if (!Utils::isValidUrl(value)) {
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