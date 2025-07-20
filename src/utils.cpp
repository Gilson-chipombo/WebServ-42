/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ansebast <ansebast@student.42luanda.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 09:12:21 by ansebast          #+#    #+#             */
/*   Updated: 2025/07/20 17:18:24 by ansebast         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "../includes/Utils.hpp"

std::vector<std::string> Utils::split(const std::string& str, const std::string& delimiter)
{
	std::vector<std::string> tab;
	size_t posStr;
	size_t count = 0;
	std::string splitItem;

	while ((posStr = str.find(delimiter, count)) != std::string::npos) {
		splitItem = str.substr(count, posStr - count);
		tab.push_back(splitItem);
		count = posStr + delimiter.length();
	}

	splitItem = str.substr(count);
	if (!splitItem.empty())
		tab.push_back(splitItem);
		
	return (tab);
}

std::string Utils::trim(const std::string& str, const std::string& delimiters)
{
	if (str.length() == 0)
		return "";
		
	size_t start = 0;
	size_t end = str.length() - 1;

	for (size_t i = 0; i < delimiters.length(); i++) {
		while (start < str.length() && str[start] == delimiters[i])
			start++;
	}
	
	for (size_t i = 0; i < delimiters.length(); i++) {
		while (end > start && str[end] == delimiters[i])
			end--;
	}
	
	return str.substr(start, end - start + 1);
}

std::string Utils::getContentType(const std::string& filePath)
{
	std::map<std::string, std::string> contentTypes =
	{
		{".html", "text/html"},
		{".css", "text/css"},
		{".js", "application/javascript"},
		{".json", "application/json"},
		{".png", "image/png"},
		{".jpg", "image/jpeg"},
		{".jpeg", "image/jpeg"},
		{".gif", "image/gif"},
		{".bmp", "image/bmp"},
		{".ico", "image/vnd.microsoft.icon"},
		{".svg", "image/svg+xml"},
		{".wav", "audio/wav"},
		{".mp4", "video/mp4"},
		{".mp3", "audio/mpeg"},
		{".ogg", "audio/ogg"},
		{".webm", "video/webm"},
		{".ts", "video/mp2t"},
		{".mov", "video/quicktime"},
		{".avi", "video/x-msvideo"},
		{".wmv", "video/x-ms-wmv"},
		{".m4a", "audio/mp4"},
		{".webp", "image/webp"}
	};

	std::string extension = filePath.substr(filePath.find_last_of('.'));
	std::map<std::string, std::string>::iterator it = contentTypes.find(extension);

	if (it != contentTypes.end())
		return it->second;
	
	return "text/plain";
}

int Utils::checkTypePath(const std::string& path)
{
	struct stat pathInfo;
	if (stat(path.c_str(), &pathInfo) != 0) {
		return -1;
	}

	if (S_ISDIR(pathInfo.st_mode))
		return 0;
	if (S_ISREG(pathInfo.st_mode))
		return 1;
	
	return 2;
}

bool Utils::isValidFile(const char *filename)
{
	std::ifstream file;

	file.open(filename);
	if (!file.is_open())
		return false;
	
	file.close();
	return true;
}

bool Utils::isValidPath(const char *path)
{
	DIR *dir = opendir(path);
	
	if (!dir)
		return false;
	
	closedir(dir);
	return true;
}

void Utils::removeCharEnd(std::string &str, const char value)
{
	if (str.empty())
		return;
	size_t len = str.length();
	if (str[len - 1] == value){
		str.erase(len - 1);
	}
}

bool Utils::isValidUrl(const std::string &str)
{
	if (str.length() == 0 || str[0] != '/')
		return false;
	
	std::string validsChars = ".-_/";
	size_t i = 1;
	while (i < str.length()) {
		if (!std::isalpha(str[i]) && !std::isdigit(str[i]) && validsChars.find(str[i]) == std::string::npos)
			return false;
		i++;
	}
	
	return true;
}

bool Utils::isWord(const std::string &str)
{
	size_t i = 0;
	
	while (i < str.length()) {
		if (!std::isalpha(str[i]))
			return false;
		i++;
	}
	
	return true;
}