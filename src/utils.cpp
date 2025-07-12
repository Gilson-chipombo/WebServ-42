/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ansebast <ansebast@student.42luanda.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 09:12:21 by ansebast          #+#    #+#             */
/*   Updated: 2025/07/12 09:52:10 by ansebast         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <iostream>
# include <vector>

std::vector<std::string> split(const std::string& str, const std::string& delimiter)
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

std::string trim(std::string &str, const char delimiter)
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

bool endsWith(const std::string& str, const std::string& suffix)
{
	if (str.length() < suffix.length())
		return false;
	
	return str.substr(str.length() - suffix.length()) == suffix;
}

std::string getContentType(const std::string& filePath)
{
	if (endsWith(filePath, ".html")) return "text/html";
	if (endsWith(filePath, ".css")) return "text/css";
	if (endsWith(filePath, ".js")) return "application/javascript";
	if (endsWith(filePath, ".json")) return "application/json";
	if (endsWith(filePath, ".png")) return "image/png";
	if (endsWith(filePath, ".jpg")) return "image/jpeg";
	if (endsWith(filePath, ".jpeg")) return "image/jpeg";
	if (endsWith(filePath, ".gif")) return "image/gif";
	if (endsWith(filePath, ".bmp")) return "image/bmp";
	if (endsWith(filePath, ".ico")) return "image/vnd.microsoft.icon";
	if (endsWith(filePath, ".svg")) return "image/svg+xml";
	if (endsWith(filePath, ".wav")) return "audio/wav";
	if (endsWith(filePath, ".mp4")) return "video/mp4";
	if (endsWith(filePath, ".mp3")) return "audio/mpeg";
	if (endsWith(filePath, ".ogg")) return "audio/ogg";
	if (endsWith(filePath, ".webm")) return "video/webm";
	if (endsWith(filePath, ".ts")) return "video/mp2t";
	if (endsWith(filePath, ".mov")) return "video/quicktime";
	if (endsWith(filePath, ".avi")) return "video/x-msvideo";
	if (endsWith(filePath, ".wmv")) return "video/x-ms-wmv";
	if (endsWith(filePath, ".m4a")) return "audio/mp4";
	if (endsWith(filePath, ".webp")) return "image/webp";

	return "text/plain";
}