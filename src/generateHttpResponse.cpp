/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   generateHttpResponse.cpp                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbravo-f <gbravo-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 17:34:56 by gbravo-f          #+#    #+#             */
/*   Updated: 2025/06/26 20:47:25 by gbravo-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/server.hpp"

const std::map<int, std::string> status_messages = {
    {200, "OK"},
    {400, "Bad Request"},
    {403, "Forbidden"},
    {404, "Not Found"},
    {405, "Method Not Allowed"},
    {500, "Internal Server Error"}
};

std::string Server::generateHttpResponse (int status, const std::string& content){
    std::stringstream  ss;
    std::ifstream file;
    std::stringstream buffer;
        
    (void) content;
    if (status == 403)
        file.open("src/defaultErrorPages/forbidden_403.html");
     else if (status == 404)
        file.open("src/defaultErrorPages/notfound_404.html");
    else if (status == 405)
        file.open("src/defaultErrorPages/methodNotAllowd_405.html");
     else if (status == 500)
        file.open("src/defaultErrorPages/internalErrorServer_500.html");
     else
        file.open("src/website/site.html");
    
    if (!file.is_open()){
        std::cout << "NAO abriu o file";
        exit(1);
    }    
    
    buffer << file.rdbuf();  
    
    ss << "HTTP/1.1 " << status << " " << status_messages.at(status) << "\r\n"
    << "Content-Type: "<< "text/html" << "\r\n"
    << "Content-Length: " << buffer.str().length() << "\r\n"
    << "\r\n"
    << buffer.str();
    
    return ss.str();
}