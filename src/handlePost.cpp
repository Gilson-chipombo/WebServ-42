/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handlePost.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbravo-f <gbravo-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 08:24:27 by dgermano          #+#    #+#             */
/*   Updated: 2025/07/24 13:47:02 by gbravo-f         ###   ########.fr       */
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
        std::string boundary = "--" + Type.substr(pos + 1);

        (void)(requisition);
        std::string b_start = boundary;
        std::string b_end = boundary + "--";

        std::cout << "\n\n\n\n\n"<< b_start << std::endl << b_end << "\n\n\n\n" << std::endl;
        pos = 0;
        while (pos != std::string::npos) {
            pos = buffer_client.find(b_start, pos);
          
            pos += b_start.length() + 2;
            
            size_t end_pos = buffer_client.find(b_end, pos);
            std::cout <<"\n\n\n\nFIM BOUNDORY:" << end_pos <<"\n\n\n";
            if (end_pos == std::string::npos) end_pos = buffer_client.find(b_end, pos);
            if (end_pos == std::string::npos) {
                std::cout << "Fim do boundary não encontrado; BREAK LOOP" << std::endl;
                break;
            }

            std::string part = buffer_client.substr(pos, end_pos - pos - 2);
            size_t content_start = part.find("\r\n\r\n");
            if (content_start == std::string::npos) {
                std::cout << "Erro: Parte malformada\n";
                continue;
            }

           
            std::istringstream part_stream(part.substr(0, content_start));
            std::string line, filename, content_type, name;
            while (std::getline(part_stream, line) && line != "\r" && !line.empty()) {
                if (line.find("Content-Disposition") != std::string::npos) {
                    size_t name_pos = line.find("name=\"");
                    if (name_pos != std::string::npos)
                        name = line.substr(name_pos + 6, line.find("\"", name_pos + 6) - name_pos - 6);
                    size_t fname_pos = line.find("filename=\"");
                    if (fname_pos != std::string::npos){
                        filename = line.substr(fname_pos + 10, line.find("\"", fname_pos + 10) - fname_pos - 10);
                    }else if (line.find("Content-Type") != std::string::npos) {
                        content_type = line.substr(line.find(": ") + 2);
                        //if (!content_type.empty() && content_type.back() == '\r')
                          // content_type.pop_back();
                    }
                }
            }
            std::cout << "\n\n\nNAME: " << name << std::endl;

            content_start += 4;
            std::string content = part.substr(content_start);

            if (!filename.empty()) {
              std::string root = serv->getServerArgs().root + "/uploads/";
                mkdir(root.c_str() , 0777);
                std::ofstream file((root + filename).c_str(), std::ios::out | std::ios::binary);
                if (file) {
                    file.write(content.c_str(), content.length());
                    file.close();
                } else
                    std::cout << "Erro ao salvar arquivo: " << filename << " (" << strerror(errno) << ")\n";
            }
            pos = end_pos;
           
        }
    }
    return ;
}