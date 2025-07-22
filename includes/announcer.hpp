/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   announcer.hpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgermano <dgermano@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/22 19:18:33 by dgermano          #+#    #+#             */
/*   Updated: 2025/07/22 19:26:34 by dgermano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ANNOUNCER_HPP
#define ANNOUNCER_HPP
#include "webserv.hpp"

class Announcer {
public:
    static void info(const std::string& tag, const std::string& msg);
    static void success(const std::string& tag, const std::string& msg);
    static void warning(const std::string& tag, const std::string& msg);
    static void error(const std::string& tag, const std::string& msg);
    static void debug(const std::string& tag, const std::string& msg);
};

#endif