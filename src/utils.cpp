/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ansebast <ansebast@student.42luanda.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 09:12:21 by ansebast          #+#    #+#             */
/*   Updated: 2025/07/08 14:08:07 by ansebast         ###   ########.fr       */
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
