/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ansebast <ansebast@student.42luanda.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 09:12:21 by ansebast          #+#    #+#             */
/*   Updated: 2025/07/08 08:26:24 by ansebast         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


# include <iostream>
# include <vector>

std::vector<std::string> split(std::string str, const char *delimiter)
{
	std::vector<std::string> tab;
	size_t posStr;
	size_t count = 0;
	std::string splitItem;

	while (true) {
		posStr = str.find(delimiter);
		if (posStr == std::string::npos)
		{
			tab.push_back(str);
			break;
		}
		splitItem = str.substr(count, posStr - count);
		tab.push_back(splitItem);
		count += posStr + 1;
		str = str.substr(count);
	}
	
	return (tab);
}
