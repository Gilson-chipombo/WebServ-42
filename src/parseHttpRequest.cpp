/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parseHttpRequest.cpp                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbravo-f <gbravo-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 20:03:09 by gbravo-f          #+#    #+#             */
/*   Updated: 2025/06/26 20:48:58 by gbravo-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/server.hpp"

void Server::parseHttpRequest(std::string buffer_client, int socket_fd)
{
    std::stringstream req_body(buffer_client);
    req_body >> method;
    req_body >> path;

    if (method != "GET" && method != "POST" && method != "DELETE"){
         std::string response = generateHttpResponse(405, "content");
         send(socket_fd, response.c_str(), response.length() , MSG_DONTWAIT);
         close(socket_fd);
    }
    std::cout<< "\nMETODO: " << method << "\nPATH: "<< path  <<"\n\n\n" << std::endl;
}
