/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Utils.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgermano <dgermano@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 09:11:37 by ansebast          #+#    #+#             */
/*   Updated: 2025/07/23 08:55:49 by dgermano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# ifndef UTILS_HPP
# define UTILS_HPP

# include <iostream>
# include <fstream>
# include <vector>
# include <map>
# include <sys/stat.h>
# include <unistd.h>
#include <dirent.h>

namespace Utils
{
	std::vector<std::string> split(const std::string& str, const std::string& delimiter);
	std::string trim(const std::string& str, const std::string& delimiters);
	std::string getContentType(const std::string& filePath);
	template <typename T>
	void print(const std::string& description, const T& value)
	{
		std::cout << description << value << std::endl;
	}
	int checkTypePath(const std::string& path);
	bool isValidFile(const char *filename);
	void removeCharEnd(std::string &str, const char value);
	bool isWord(const std::string &str);
	bool isValidPath(const char *path);
	bool isValidUrl(const std::string &str);
}

# endif