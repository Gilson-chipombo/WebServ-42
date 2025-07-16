/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Utils.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ansebast <ansebast@student.42luanda.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 09:11:37 by ansebast          #+#    #+#             */
/*   Updated: 2025/07/16 13:06:52 by ansebast         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# ifndef UTILS_HPP
# define UTILS_HPP

# include <iostream>
# include <vector>
# include <map>

namespace Utils
{
	std::vector<std::string> split(const std::string& str, const std::string& delimiter);
	std::string trim(const std::string &str, const char delimiter);
	std::string getContentType(const std::string& filePath);
	template <typename T>
	void print(const std::string& description, const T& value)
	{
		std::cout << description << value << std::endl;
	}
}

# endif