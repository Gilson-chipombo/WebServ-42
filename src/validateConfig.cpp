/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validateConfig.cpp                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ansebast <ansebast@student.42luanda.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 09:12:21 by ansebast          #+#    #+#             */
/*   Updated: 2025/07/29 14:14:37 by ansebast         ###   ########.fr       */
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
		Announcer::error("Server-Configuration", "Configuration file error in line: " + line);
		return false;
	}

	ss >> brackets;
	if (brackets != "{" || !ss.eof()) {
		Announcer::error("Server-Configuration", "Configuration file error in line: " + line);
		return false;
	}
	return true;
}

bool parsePortLine(const std::string& line, int& portVar)
{
	std::stringstream ss(line);
	std::string listen;
	int portValue;
	std::string semicolon;

	ss >> listen;
	if (listen != "listen") {
		Announcer::error("Server-Configuration", "Configuration file error in line: " + line);
		return false;
	}

	ss >> portValue;
	if (ss.fail() || portValue < 1 || portValue > 65535) {
		Announcer::error("Server-Configuration", "Configuration file error in line: " + line);
		return false;
	}

	ss >> semicolon;
	if (semicolon != ";" || !ss.eof()) {
		Announcer::error("Server-Configuration", "Configuration file error in line: " + line);
		return false;	
	}

	portVar = portValue;
	return true;
}

bool parseServerNameLine(std::string &line, std::string& nameVar)
{
	Utils::removeCharEnd(line, ';');
	std::stringstream ss(line);
	std::string key;
	std::string value;
	
	ss >> key;
	if (key != "server_name") {
		Announcer::error("Server-Configuration", "Configuration file error in line: " + line);
		return false;
	}

	ss >> value;
	if (!Utils::isWord(value) || !ss.eof()) {
		Announcer::error("Server-Configuration", "Configuration file error in line: " + line);
		return false;
	}
	nameVar = value;
	
	return true;
}

bool parseRootLine(std::string &line, std::string& rootVar)
{
	Utils::removeCharEnd(line, ';');
	std::stringstream ss(line);
	std::string key;
	std::string value;
	
	ss >> key;
	if (key != "root") {
		Announcer::error("Server-Configuration", "Configuration file error in line: " + line);
		return false;
	}

	ss >> value;
	if (Utils::checkTypePath(value) != 0 || !Utils::isValidPath(value.c_str()) || !ss.eof()) {
		Announcer::error("Server-Configuration", "Configuration file error in line: " + line);
		return false;
	}
	rootVar = value;
	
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
		Announcer::error("Server-Configuration", "Configuration file error in line: " + line);
		return false;
	}
	
	ss >> statusCode;
	if (ss.fail()) {
		Announcer::error("Server-Configuration", "Configuration file error in line: " + line);
		return false;
	}

	ss >> file;
	if (Utils::checkTypePath(file) != 1 || !Utils::isValidFile(file.c_str()) || !ss.eof()) {
		Announcer::error("Server-Configuration", "Configuration file error in line: " + line);
		return false;
	}
	serverErrorPages[statusCode] = file;
	
	return true;
}

bool parseIndexLine(std::string& line, std::string& indexVar)
{
	Utils::removeCharEnd(line, ';');
	std::stringstream ss(line);
	std::string key;
	std::string value;

	ss >> key;
	if (key != "index") {
		Announcer::error("Server-Configuration", "Configuration file error in line: " + line);
		return false;
	}

	ss >> value;
	if (!ss.eof()) {
		Announcer::error("Server-Configuration", "Configuration file error in line: " + line);
		return false;
	}
	indexVar = value;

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
		Announcer::error("Server-Configuration", "Configuration file error in line: " + line);
		return false;
	}

	ss >> value;
	if (ss.fail() || !ss.eof()) {
		Announcer::error("Server-Configuration", "Configuration file error in line: " + line);
		return false;
	}
	var = value;

	return true;
}

bool parseLocationPathLine(std::string &line, std::string& pathVar)
{
	std::string directive;
	std::string value;
	std::string brackets;
	std::stringstream ss(line);
	
	ss >> directive;
	if (directive != "location") {
		Announcer::error("Server-Configuration", "Configuration file error in line: " + line);
		return false;
	}

	ss >> value;
	if (!Utils::isValidUrl(value)) {
		Announcer::error("Server-Configuration", "Configuration file error in line: " + line);
		return false;
	}
	
	ss >> brackets;
	if (brackets != "{" || !ss.eof()) {
		Announcer::error("Server-Configuration", "Configuration file error in line: " + line);
		return false;
	}
	pathVar = value;
	
	return true;
}

bool parseClosedBlockLine(const std::string& line)
{
	std::string brackets;
	std::stringstream ss(line);

	ss >> brackets;
	if (brackets != "}" || !ss.eof()) {
		Announcer::error("Server-Configuration", "Configuration file error in line: " + line);
		return false;
	}
	
	return true;
}

bool parseAutoindexLine(std::string& line, bool& autoindexVar)
{
	Utils::removeCharEnd(line, ';');
	std::string directive;
	std::string value;
	std::stringstream ss(line);
	
	ss >> directive;
	if (directive != "autoindex") {
		Announcer::error("Server-Configuration", "Configuration file error in line: " + line);
		return false;
	}

	ss >> value;
	if ((value != "on" && value != "off") || !ss.eof()) {
		Announcer::error("Server-Configuration", "Configuration file error in line: " + line);
		return false;
	}
	autoindexVar = (value == "on") ? true : false;

	return true;
}

bool parseAllowedMehtodsLine(std::string &line, std::vector<std::string>& allowedMethodsVar)
{
	Utils::removeCharEnd(line, ';');
	std::string directive;
	std::string value;
	std::stringstream ss(line);

	ss >> directive;
	if (directive != "allowed_methods") {
		Announcer::error("Server-Configuration", "Configuration file error in line: " + line);
		return false;
	}
	
	while (!ss.eof())
	{
		ss >> value;
		if (value != "GET" && value != "POST" && value != "DELETE") {
			Announcer::error("Server-Configuration", "Configuration file error in line: " + line);
			return false;
		}
		allowedMethodsVar.push_back(value);
	}
	
	return true;
}

bool parseUploadLine(std::string& line, ServerConfig::ServerArgs& server)
{
	std::string directive;
	std::string status;
	std::string root;
	std::stringstream ss(line);

	ss >> directive;
	if (directive != "upload") {
		Announcer::error("Server-Configuration", "Configuration file error in line: " + line);
		return false;
	}

	ss >> status;
	if (status != "on" && status != "off") {
		Announcer::error("Server-Configuration", "Configuration file error in line: " + line);
		return false;
	}

	ss >> root;
	if (Utils::checkTypePath(root) != 0 || !Utils::isValidPath(root.c_str()) || !ss.eof()) {
		Announcer::error("Server-Configuration", "Configuration file error in line: " + line);
		return false;
	}
	server.uploadAuthorization = (status == "on") ? true : false;
	server.storageLocation = root;

	return true;
}

bool parseCgiExtensionLine(const std::string& line, std::string& extensionVar)
{
	std::string directive;
	std::string value;
	std::stringstream ss(line);

	ss >> directive;
	if (directive != "cgi_extension") {
		Announcer::error("Server-Configuration", "Configuration file error in line: " + line);
		return false;
	}

	ss >> value;
	if ((value != ".php" && value != ".py") || !ss.eof()) {
		Announcer::error("Server-Configuration", "Configuration file error in line: " + line);
		return false;
	}
	extensionVar = value;

	return true;
}

bool parseCgiPathLine(const std::string& line, std::string& pathVar)
{
	std::string directive;
	std::string value;
	std::stringstream ss(line);

	ss >> directive;
	if (directive != "cgi_path") {
		Announcer::error("Server-Configuration", "Configuration file error in line: " + line);
		return false;
	}

	ss >> value;
	if (!ss.eof()) {
		Announcer::error("Server-Configuration", "Configuration file error in line: " + line);
		return false;
	}
	pathVar = value;

	return true;
}

bool parseRedirectLine(const std::string& line, ServerConfig::LocationArgs& location)
{
	std::stringstream ss(line);
	std::string directive;
	int statusCode;
	std::string path;

	ss >> directive;
	if (directive != "return") {
		Announcer::error("Server-Configuration", "Configuration file error in line: " + line);
		return false;
	}

	ss >> statusCode;
	if (ss.fail() || statusCode < 300 || statusCode > 308) {
		Announcer::error("Server-Configuration", "Configuration file error in line: " + line);
		return false;
	}

	ss >> path;
	if (!ss.eof()) {
		Announcer::error("Server-Configuration", "Configuration file error in line: " + line);
		return false;
	}
	location.redirectPath = path;
	location.redirectStatusCode = statusCode;
	return true;
}

bool parseLocation(std::ifstream &file, std::string &line, ServerConfig::ServerArgs& config)
{
	ServerConfig::LocationArgs location = ServerConfig::LocationArgs();
	location.root = config.root;
	location.isRedirection = false;

	if (!parseLocationPathLine(line, location.path))
		return false;
	
	while (getline(file, line))
	{
		line = Utils::trim(line, " \t\n");
		if (line.compare(0, 1, "#") == 0)
			continue;
		if (line.find("root") != std::string::npos) {
			if (!parseRootLine(line, location.root))
				return false;
		}
		else if (line.find("autoindex") != std::string::npos) {
			if (!parseAutoindexLine(line, location.autoindex))
				return false;
		}
		else if (line.find("index") != std::string::npos) {
			if (!parseIndexLine(line, location.index))
				return false;
		}
		else if (line.find("allowed_methods") != std::string::npos) {
			if (!parseAllowedMehtodsLine(line, location.allowedMethods))
				return false;
		}
		else if (line.find("cgi_extension") != std::string::npos) {
			if (!parseCgiExtensionLine(line, location.cgiExtension))
				return false;
			location.isCgi = true;
		}
		else if (line.find("cgi_path") != std::string::npos) {
			if (!parseCgiPathLine(line, location.cgiPath))
				return false;
			location.isCgi = true;
		}
		else if (line.find("return") != std::string::npos) {
			if (!parseRedirectLine(line, location))
				return false;
			location.isRedirection = true;
		}
		else if (line.find("}") != std::string::npos) {
			break;
		}
		else {
			Announcer::error("Server-Configuration", "Configuration file error in line: " + line);
			return false;
		}
	}
	config.locations.push_back(location);
	
	return true;
}