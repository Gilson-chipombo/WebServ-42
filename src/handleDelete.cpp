/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handleDelete.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgermano <dgermano@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 08:24:27 by dgermano          #+#    #+#             */
/*   Updated: 2025/07/22 19:11:17 by dgermano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/webserv.hpp"

static std::string getLocation(std::string path, ServerConfig::ServerArgs serverConfig)
{
    struct stat sb;
    stat((serverConfig.root + path).c_str(), &sb);
    if (S_ISREG(sb.st_mode))
        return path;
    std::string local = path.substr(0, path.rfind('/'));
    if (local.empty())
        return path;
    return local;
}

void handleDelete(Server * serv, std::string path)
{
    ServerConfig::ServerArgs serverConfig = serv->getServerArgs();
    std::string location = getLocation(path, serverConfig);

    std::cout << RED << "Handle Delete" << ER << std::endl; 
    for (size_t i = 0; i < serverConfig.locations.size(); i++)
    {
        struct ServerConfig::LocationArgs local = serverConfig.locations[i]; 
        std::cout << YELLOW << "Location Defined:" << local.path << " Compare with " << location << ER << std::endl; 
        
        if(local.path == location)
        {
            for (std::vector<std::string>::iterator methods = local.allowedMethods.begin(); methods != local.allowedMethods.end(); methods++)
            {
                if (*methods == "DELETE")
                {
                    path = serverConfig.root + path;
                    if (access(path.c_str(), F_OK) == 0)
                        std::remove(path.c_str());
                    else
                         std::cout << RED << "file not exist" << ER << std::endl;
                    serv->setStatus(200);
                    return ;
                }
            }
            std::cout << "Forbidden Method" << std::endl;
            serv->setStatus(403);
        }
    }
    std::cout << RED << "NO Location Defined" << ER << std::endl;

    // generateHttpResponse(404, "not found");
    return ;
}
