/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parseHttpRequest.cpp                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbravo-f <gbravo-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 20:03:09 by gbravo-f          #+#    #+#             */
/*   Updated: 2025/07/16 18:01:03 by gbravo-f         ###   ########.fr       */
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
        std::stringstream response;

        std::cout << "Parsing multipart, boundary: " << boundary << std::endl;

        while (pos != std::string::npos) {
            pos = body.find(boundary_start, pos);
            if (pos == std::string::npos) {
                response << "Erro: Boundary não encontrado\n";
                break;
            }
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

            // Parsear cabeçalhos da parte
            std::istringstream part_stream(part.substr(0, content_start));
            std::string line, filename, content_type, name;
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

            // Extrair conteúdo binário
            content_start += 4; // Pular \r\n\r\n
            std::string content = part.substr(content_start);

            // Salvar arquivo
            if (!filename.empty()) {
                // Validar Content-Type (mais flexível)
                if (content_type.find("image/") == std::string::npos && content_type != "application/pdf") {
                    response << "Arquivo não suportado: " << filename << " (Content-Type: " << content_type << ")\n";
                    continue;
                }

                std::ofstream out_file("Uploads/" + filename, std::ios::binary);
                if (out_file) {
                    out_file.write(content.c_str(), content.length());
                    out_file.close();
                    response << "Arquivo salvo: " << filename << "\n";
                } else {
                    response << "Erro ao salvar arquivo: " << filename << " (" << strerror(errno) << ")\n";
                }
            } else {
                response << "Campo: " << name << ", Valor: " << content << "\n";
            }
            pos = end_pos;
        }

       std::cout << response.str();
    }