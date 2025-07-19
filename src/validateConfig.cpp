/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validateConfig.cpp                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ansebast <ansebast@student.42luanda.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 09:12:21 by ansebast          #+#    #+#             */
/*   Updated: 2025/07/19 11:10:10 by ansebast         ###   ########.fr       */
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