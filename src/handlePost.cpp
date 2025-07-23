/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handlePost.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbravo-f <gbravo-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 08:24:27 by dgermano          #+#    #+#             */
/*   Updated: 2025/07/23 19:46:30 by gbravo-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/webserv.hpp"

void handlePost(std::stringstream* requisition, Server * serv, std::string ctLine, std::string buffer_client)
{
    std::string contentType;
    std::string Type;
    std::string aux;
    std::string line;
    std::stringstream element(ctLine);
    element >> contentType >> Type >> aux;
    std::cout << WHITE << ctLine;
    if (contentType == "multipart/form-data;")
    {
        size_t pos = Type.find('=');
        size_t b_end;
        size_t b_start;
        std::string boundary = "--" + Type.substr(pos + 1);
        std::string body;
        std::string cD;
        std::string cT;
        std::getline(*requisition, line);
        std::getline(*requisition, cD);
        std::getline(*requisition, cT);
        
        b_start = (cD.find("filename=\"") + std::string("filename=\"").length());
        b_end = cD.find("\"\r");
        
        std::string filename = cD.substr(b_start, b_end - b_start);
        
        b_start = cT.find(": ");
        b_end = cT.find("\r\n");
        
        std::string contType = cT.substr(b_start + 2, b_end - b_start);
		
        if (!contType.empty())
            contType.erase(contType.end() - 1);
        
        b_start = buffer_client.find(contType + "\r\n\r\n") + 4 + contType.length();
        
        b_end = buffer_client.find(boundary + "--");
        body = buffer_client.substr(b_start, b_end - b_start);
        
        std::string root = serv->getServerArgs().root + "/uploads/";
        
        mkdir(root.c_str() , 0777);
        
        std::ofstream file((root + filename).c_str(), std::ios::out | std::ios::binary);
        if (file.is_open()) {
            file.write(body.c_str(), body.length());
            file.close();
        } else
            std::cerr << "Erro ao abrir arquivo para escrita" << std::endl;
    }
    return ;
}