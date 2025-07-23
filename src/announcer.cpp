/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   announcer.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgermano <dgermano@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/22 19:22:17 by dgermano          #+#    #+#             */
/*   Updated: 2025/07/23 12:13:13 by dgermano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/announcer.hpp"

void Announcer::info(const std::string& tag, const std::string& msg)
{
    if (tag == "GET" || tag == "POST" || tag == "DELETE")
        std::cout << "\033[1;36m[INFO]\033[0m "<< ER WHITE "[" YELLOW << tag << ER WHITE << "] " << WHITE << msg << ER << std::endl;
    else    
        std::cout << "\033[1;36m[INFO]\033[0m "<< WHITE "[" << tag << "] " << msg << ER << std::endl;
}

void Announcer::success(const std::string& tag, const std::string& msg)
{
    std::cout << "\033[1;32m[SUCCESS]\033[0m "<< WHITE "[\033[40m" << tag << "] " << msg << ER << std::endl;
}

void Announcer::warning(const std::string& tag, const std::string& msg)
{
    std::cout << "\033[1;33m[WARNING]\033[0m "<< WHITE "[" << tag << "] " << msg << ER << std::endl;
}

void Announcer::error(const std::string& tag, const std::string& msg)
{
    if (tag == "Server-Configuration")
        std::cout << "\033[1;31m[ERROR]\033[0m "<< ER WHITE "[" RED << tag << ER WHITE << "] " << WHITE << msg << ER << std::endl;
    else
        std::cout << "\033[1;31m[ERROR]\033[0m "<< WHITE "[" << tag << "] " << msg << ER << std::endl;
}

void Announcer::debug(const std::string& tag, const std::string& msg)
{
    std::cout << "\033[1;31m[DEBUG]\033[0m "<< ER WHITE "[" GREEN << tag << ER WHITE << "] " << WHITE << msg << ER << std::endl;
}