# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: dgermano <dgermano@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/06/10 09:11:57 by ansebast          #+#    #+#              #
#    Updated: 2025/07/22 19:30:45 by dgermano         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CXX = c++
FLAGS = -Wall -Wextra -Werror -g -std=c++98
NAME = webserv
SRC = $(addprefix src/, server.cpp webserv.cpp main.cpp generateHttpResponse.cpp parseHttpRequest.cpp  \
						ServerConfig.cpp utils.cpp handleClients.cpp multiplexing.cpp handlePost.cpp \
						validateConfig.cpp announcer.cpp handleDelete.cpp) 
OBJS = $(SRC:src/%.cpp=build/%.o)


all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(FLAGS) $(OBJS) -o $(NAME)

build/%.o: src/%.cpp
	@mkdir -p build
	$(CXX) $(FLAGS) -c $< -o $@	

clean:
	rm -rf $(OBJS)

fclean: clean
	rm -rf $(NAME)

re: fclean all

run:
	@./webserv
