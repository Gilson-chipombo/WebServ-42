/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parseHttpRequest.cpp                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbravo-f <gbravo-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 20:03:09 by gbravo-f          #+#    #+#             */
/*   Updated: 2025/07/16 16:27:42 by gbravo-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/server.hpp"

void Server::parseHttpRequest(std::string buffer_client, int socket_fd)
{

    
    std::stringstream req_stream(buffer_client);
        std::string line;

        // 1. Parsear a linha de requisição
        if (!std::getline(req_stream, line) || line.empty()) {
            std::string response = generateHttpResponse(400, "Invalid Request");
            send(socket_fd, response.c_str(), response.length(), MSG_DONTWAIT);
            close(socket_fd);
            return;
        }

        std::istringstream line_stream(line);
        line_stream >> method >> path >> protocol;

        // Validar método
        if (method != "GET" && method != "POST" && method != "DELETE") {
            std::string response = generateHttpResponse(405, "Method Not Allowed");
            send(socket_fd, response.c_str(), response.length(), MSG_DONTWAIT);
            close(socket_fd);
            return;
        }

        // 2. Parsear cabeçalhos
        while (std::getline(req_stream, line) && line != "\r" && !line.empty()) {
            size_t pos = line.find(": ");
            if (pos != std::string::npos) {
                std::string key = line.substr(0, pos);
                std::string value = line.substr(pos + 2);
                if (!value.empty() && value.back() == '\r') {
                    value.pop_back(); // Remover '\r'
                }
                headers[key] = value;
            }
        }

        // 3. Parsear o corpo (se houver)
        if (method == "POST" && headers.find("Content-Length") != headers.end()) {
            int content_length = std::stoi(headers["Content-Length"]);
            body.resize(content_length);

            // Ler o corpo do stream
            req_stream.read(&body[0], content_length);

            // Se o buffer não contém o corpo completo, ler mais do socket
            int bytes_read = req_stream.gcount();
            while (bytes_read < content_length) {
                char buffer[4096];
                int bytes_received = recv(socket_fd, buffer, std::min(10, content_length - bytes_read), 0);
                if (bytes_received <= 0) {
                    std::string response = generateHttpResponse(400, "Incomplete Request");
                    send(socket_fd, response.c_str(), response.length(), MSG_DONTWAIT);
                    close(socket_fd);
                    return;
                }
                body.replace(bytes_read, bytes_received, buffer, bytes_received);
                bytes_read += bytes_received;
            }
        }

        // 4. Processar o corpo com base no Content-Type
        if (!body.empty() && headers.find("Content-Type") != headers.end()) {
            std::string content_type = headers["Content-Type"];
            if (content_type.find("application/x-www-form-urlencoded") != std::string::npos) {
                // Parsear formulário URL-encoded
                std::cout << "Form data: " << body << std::endl;
            } else if (content_type.find("multipart/form-data") != std::string::npos) {
                // Parsear multipart (para arquivos, por exemplo)
                std::string boundary = content_type.substr(content_type.find("boundary=") + 9);
                parseMultipartFormData(body, boundary);
            } else if (content_type == "application/json") {
                // Parsear JSON
                std::cout << "JSON data: " << body << std::endl;
            }
        }

        // 5. Enviar resposta de sucesso (exemplo)
        std::string response_content = "Request parsed successfully!\nMethod: " + method +
                                      "\nPath: " + path + "\nBody: " + body;
        std::string response = generateHttpResponse(200, response_content);
        send(socket_fd, response.c_str(), response.length(), MSG_DONTWAIT);
        
}


void Server::parseMultipartFormData(const std::string& body, const std::string& boundary) {
        std::string boundary_start = "--" + boundary;
        std::string boundary_end = "--" + boundary + "--";
        size_t pos = 0;

        while (pos != std::string::npos) {
            pos = body.find(boundary_start, pos);
            if (pos == std::string::npos) break;
            pos += boundary_start.length() + 2; // Pular boundary e \r\n

            size_t end_pos = body.find(boundary_start, pos);
            if (end_pos == std::string::npos) end_pos = body.find(boundary_end, pos);
            if (end_pos == std::string::npos) break;

            std::string part = body.substr(pos, end_pos - pos);
            std::istringstream part_stream(part);
            std::string line;

            std::string filename, content_type, name;
            while (std::getline(part_stream, line) && line != "\r" && !line.empty()) {
                if (line.find("Content-Disposition") != std::string::npos) {
                    size_t name_pos = line.find("name=\"");
                    if (name_pos != std::string::npos) {
                        name = line.substr(name_pos + 6, line.find("\"", name_pos + 6) - name_pos - 6);
                    }
                    size_t fname_pos = line.find("filename=\"");
                    if (fname_pos != std::string::npos) {
                        filename = line.substr(fname_pos + 10, line.find("\"", fname_pos + 10) - fname_pos - 10);
                    }
                } else if (line.find("Content-Type") != std::string::npos) {
                    content_type = line.substr(line.find(": ") + 2);
                    if (!content_type.empty() && content_type.back() == '\r') {
                        content_type.pop_back();
                    }
                }
            }

            // Pular linha em branco após cabeçalhos
            std::getline(part_stream, line);

            // Ler conteúdo da parte
            std::stringstream content_stream;
            while (std::getline(part_stream, line) && line.find(boundary_start) == std::string::npos &&
                   line.find(boundary_end) == std::string::npos) {
                content_stream << line << "\n";
            }
            std::string content = content_stream.str();
            if (!content.empty() && content.back() == '\n') content.pop_back();
            if (!content.empty() && content.back() == '\r') content.pop_back();

            // Salvar arquivo, se for um
            if (!filename.empty()) {
                std::ofstream out_file("uploads/" + filename, std::ios::binary);
                if (out_file) {
                    out_file.write(content.c_str(), content.length());
                    out_file.close();
                    std::cout << "Arquivo salvo: " << filename << std::endl;
                }
            } else {
                std::cout << "Campo: " << name << ", Valor: " << content << std::endl;
            }

            pos = end_pos;
        }
       
    }