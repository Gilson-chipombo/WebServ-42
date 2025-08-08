/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgermano <dgermano@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 09:12:21 by ansebast          #+#    #+#             */
/*   Updated: 2025/07/28 15:37:08 by dgermano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "../includes/Utils.hpp"

std::string Utils::trim(const std::string& str, const std::string& delimiters)
{
	size_t start;
	size_t end;
	
	if (str.length() == 0)
		return "";
	if ((start = str.find_first_not_of(delimiters)) == std::string::npos)
		start = 0;
	if ((end = str.find_last_not_of(delimiters)) == std::string::npos)
		end = str.length() - 1;
	
	return str.substr(start, end - start + 1);
}

std::string Utils::getContentType(const std::string& filePath)
{
	std::map<std::string, std::string> contentTypes;
	contentTypes[".html"] = "text/html";
	contentTypes[".css"] = "text/css";
	contentTypes[".js"] = "application/javascript";
	contentTypes[".json"] = "application/json";
	contentTypes[".png"] = "image/png";
	contentTypes[".jpg"] = "image/jpeg";
	contentTypes[".jpeg"] = "image/jpeg";
	contentTypes[".gif"] = "image/gif";
	contentTypes[".bmp"] = "image/bmp";
	contentTypes[".ico"] = "image/vnd.microsoft.icon";
	contentTypes[".svg"] = "image/svg+xml";
	contentTypes[".wav"] = "audio/wav";
	contentTypes[".mp4"] = "video/mp4";
	contentTypes[".mp3"] = "audio/mpeg";
	contentTypes[".ogg"] = "audio/ogg";
	contentTypes[".webm"] = "video/webm";
	contentTypes[".ts"] = "video/mp2t";
	contentTypes[".mov"] = "video/quicktime";
	contentTypes[".avi"] = "video/x-msvideo";
	contentTypes[".wmv"] = "video/x-ms-wmv";
	contentTypes[".m4a"] = "audio/mp4";
	contentTypes[".webp"] = "image/webp";
	contentTypes[".pdf"] = "application/pdf";

	size_t dotPos = filePath.find_last_of('.');
	if (dotPos == std::string::npos)
		return "text/plain";

	std::string extension = filePath.substr(dotPos);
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

bool Utils::isValidBinary(const char *filename)
{
	if (access(filename, F_OK) != 0)
		return false;
	if (access(filename, X_OK) != 0)
		return false;
	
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

bool Utils::isValidHostName(const std::string &str)
{
	std::string validsChars = ".-";
	size_t i = 0;
	size_t len = str.length();
	if (len == 0 || len > 253)
		return false;
	if ((!std::isalpha(str[0]) && !std::isdigit(str[0])) || (!std::isalpha(str[len - 1]) && !std::isdigit(str[len - 1])))
		return false;

	while (++i < len) {
		if (!std::isalpha(str[i]) && !std::isdigit(str[i]) && validsChars.find(str[i]) == std::string::npos )
			return false;
	}
	
	return true;
}

size_t Utils::strToInt(const std::string& str)
{
	std::stringstream ss(str);
	size_t number;

	ss >> number;
	return number;
}

std::string Utils::urlDecode(const std::string &str)
{
    std::string result;
    for (std::size_t i = 0; i < str.length(); ++i)
    {
        if (str[i] == '%' && i + 2 < str.length())
        {
            char hex[3] = { str[i + 1], str[i + 2], '\0' };
            if (isxdigit(hex[0]) && isxdigit(hex[1]))
            {
                int value;
                std::istringstream(hex) >> std::hex >> value;
                result += static_cast<char>(value);
                i += 2;
            }
            else
            {
                result += str[i];
            }
        }
        else
        {
            result += str[i];
        }
    }
    return result;
}