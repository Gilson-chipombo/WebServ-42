/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handleDelete.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgermano <dgermano@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 08:24:27 by dgermano          #+#    #+#             */
/*   Updated: 2025/08/01 12:25:17 by dgermano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/webserv.hpp"

static std::pair<std::string, std::string> getLocation(std::string path, ServerConfig::ServerArgs serverConfig)
{
    struct stat sb;
    std::pair<std::string, std::string> location;
    
    stat((serverConfig.root + path).c_str(), &sb);
    if (S_ISREG(sb.st_mode))
        location.first = path;
        
    std::string local = path.substr(0, path.find('/'));
    (local.empty()) ? location.first = path : location.first = local;
    
    if (location.first[0] == '/')
    {
        const char* _path = location.first.c_str();
        std::string tmp = _path + 1;
        location.second = location.first.substr(0 , tmp.find("/") + 1);
    }
    
    return location;

}

void handleDelete(Server * serv, std::string path)
{
    ServerConfig::ServerArgs serverConfig = serv->getServerArgs();
    std::pair<std::string, std::string> location ;
    location = getLocation(path, serverConfig);
    
    for (size_t i = 0; i < serverConfig.locations.size(); i++)
    {
        struct ServerConfig::LocationArgs local = serverConfig.locations[i]; 
        std::cout << YELLOW << local.path << " Compare with " << location.first << " || " << location.second << ER << std::endl;
        if(local.path == location.first || local.path == location.second)
        {
            for (std::vector<std::string>::iterator methods = local.allowedMethods.begin(); methods != local.allowedMethods.end(); methods++)
            {
                if (*methods == "DELETE")
                {
                    path = serverConfig.root + path;
                    if (access(path.c_str(), F_OK) == 0)
                        std::remove(path.c_str());
                    else
                        Announcer::info("Conf-File", "File not exist");
                    // serv->setStatus(200);
                    return ;
                }
            }
            Announcer::info("Conf-File", "Forbidden DELETE Method in " + local.path);
            serv->setStatus(403);
        }
    }
    Announcer::info("Conf-File", "NO Location Defined");
    // generateHttpResponse(404, "not found");
    return ;
}
