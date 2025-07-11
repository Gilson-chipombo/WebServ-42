/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ansebast <ansebast@student.42luanda.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 09:12:21 by ansebast          #+#    #+#             */
/*   Updated: 2025/07/11 06:58:28 by ansebast         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


# include <iostream>
# include <vector>

std::vector<std::string> split(std::string str, const std::string delimiter)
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