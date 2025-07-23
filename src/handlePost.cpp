/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handlePost.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbravo-f <gbravo-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 08:24:27 by dgermano          #+#    #+#             */
/*   Updated: 2025/07/23 18:53:36 by gbravo-f         ###   ########.fr       */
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


/*
void Server::parseMultipartFormData(const std::string& body, const std::string& boundary) {
        std::string boundary_start = "--" + boundary;
        std::string boundary_end = "--" + boundary + "--";
        size_t pos = 0;
        std::stringstream response;

        std::cout << "Parsing multipart, boundary: " << boundary << std::endl;

        while (pos != std::string::npos) {
            pos = body.find(boundary_start, pos);
            pos += boundary_start.length() + 2; // Pular boundary e \r\n

            size_t end_pos = body.find(boundary_start, pos);
            if (end_pos == std::string::npos) end_pos = body.find(boundary_end, pos);
            if (end_pos == std::string::npos) {
                response << "Erro: Fim do boundary não encontrado\n";
                break;
            }

            std::string part = body.substr(pos, end_pos - pos - 2); // Remover \r\n final
            size_t content_start = part.find("\r\n\r\n");
            if (content_start == std::string::npos) {
                response << "Erro: Parte malformada\n";
                continue;
            }

           
            std::istringstream part_stream(part.substr(0, content_start));  // Parsear cabeçalhos da parte
            std::string line, filename, content_type, name;
            while (std::getline(part_stream, line) && line != "\r" && !line.empty()) {
                if (line.find("Content-Disposition") != std::string::npos) {
                    size_t name_pos = line.find("name=\"");
                    if (name_pos != std::string::npos)
                        name = line.substr(name_pos + 6, line.find("\"", name_pos + 6) - name_pos - 6);
                    size_t fname_pos = line.find("filename=\"");
                    if (fname_pos != std::string::npos)
                        filename = line.substr(fname_pos + 10, line.find("\"", fname_pos + 10) - fname_pos - 10);
                } else if (line.find("Content-Type") != std::string::npos) {
                    content_type = line.substr(line.find(": ") + 2);
                    if (!content_type.empty() && content_type.back() == '\r')
                        content_type.pop_back();
                }
            }

            // Extrair conteúdo binário
            content_start += 4; // Pular \r\n\r\n
            std::string content = part.substr(content_start);

            // Salvar arquivo
            if (!filename.empty()) {
              
                std::ofstream out_file("Uploads/" + filename, std::ios::binary);
                if (out_file) {
                    out_file.write(content.c_str(), content.length());
                    out_file.close();
                    response << "Arquivo salvo: " << filename << "\n";
                } else
                    response << "Erro ao salvar arquivo: " << filename << " (" << strerror(errno) << ")\n";
            } else
                response << "Campo: " << name << ", Valor: " << content << "\n";
            pos = end_pos;
        }
       std::cout << response.str();
    }

    */