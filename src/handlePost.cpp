/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handlePost.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbravo-f <gbravo-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 08:24:27 by dgermano          #+#    #+#             */
/*   Updated: 2025/07/24 15:33:06 by gbravo-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/webserv.hpp"

void handlePost(std::stringstream* requisition, Server* serv, std::string ctLine, std::string buffer_client)
{
    std::string contentType;
    std::string Type;
    std::string aux;
    std::string nome, idade;
    std::stringstream element(ctLine);
    element >> contentType >> Type >> aux;
    std::cout << WHITE << ctLine;

    (void)requisition;
    if (contentType == "multipart/form-data;")
    {
        std::string boundary = "--" + Type.substr(Type.find("=") + 1);
        std::string end_boundary = boundary + "--";

        size_t pos = buffer_client.find(boundary);

        while (pos != std::string::npos) {
            pos += boundary.size();
            if (buffer_client[pos] == '\r' && buffer_client[pos + 1] == '\n')
                pos += 2;

            size_t next_boundary = buffer_client.find(boundary, pos);
            if (next_boundary == std::string::npos)
                break;

            std::string part = buffer_client.substr(pos, next_boundary - pos);
            size_t header_end = part.find("\r\n\r\n");
            std::string headers = part.substr(0, header_end);
            std::string content = part.substr(header_end + 4);
            std::string name, filename;
            std::istringstream header_stream(headers);
            std::string line;

            while (std::getline(header_stream, line)) {
                if (!line.empty() && line[line.size() - 1] == '\r')
                    line.erase(line.size() - 1, 1);

                if (line.find("Content-Disposition") != std::string::npos) {
                    size_t name_pos = line.find("name=\"");
                    if (name_pos != std::string::npos)
                        name = line.substr(name_pos + 6, line.find("\"", name_pos + 6) - name_pos - 6);
                    size_t fname_pos = line.find("filename=\"");
                    if (fname_pos != std::string::npos)
                        filename = line.substr(fname_pos + 10, line.find("\"", fname_pos + 10) - fname_pos - 10);
                }
            }

            while (!content.empty() && (content[content.size() - 1] == '\r' || content[content.size() - 1] == '\n'))
                content.erase(content.size() - 1, 1);

            if (!filename.empty()) {
              std::string root = serv->getServerArgs().root + "/uploads/";
                mkdir(root.c_str() , 0777);
                std::ofstream file((root + filename).c_str(), std::ios::out | std::ios::binary);
                if (file) {
                    file.write(content.c_str(), content.length());
                    file.close();
                }
            }
            if (name == "nome")
                nome = content;
            else if (name == "idade")
                idade = content;
            pos = next_boundary;
            std::cout << "Nome recebido: " << nome << "\n\n\n\n" << std::endl;
            std::cout << "Idade recebida: " << idade << "\n\n\n\n" << std::endl;
        }
    }
    return;
}