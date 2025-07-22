/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   announcer.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgermano <dgermano@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/22 19:22:17 by dgermano          #+#    #+#             */
/*   Updated: 2025/07/22 19:34:17 by dgermano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/announcer.hpp"

void Announcer::info(const std::string& tag, const std::string& msg)
{
    std::cout << "\033[1;32m[INFO]\033[0m [" << tag << "] " << msg << std::endl;
}

void Announcer::success(const std::string& tag, const std::string& msg)
{
    std::cout << "\033[1;36m[SUCCESS]\033[0m [" << tag << "] " << msg << std::endl;
}

void Announcer::warning(const std::string& tag, const std::string& msg)
{
    std::cout << "\033[1;33m[WARNING]\033[0m [" << tag << "] " << msg << std::endl;
}

void Announcer::error(const std::string& tag, const std::string& msg)
{
    std::cout << "\033[1;31m[ERROR]\033[0m [" << tag << "] " << msg << std::endl;
}

void Announcer::debug(const std::string& tag, const std::string& msg)
{
    std::cout << "\033[1;34m[DEBUG]\033[0m [" << tag << "] " << msg << std::endl;
}