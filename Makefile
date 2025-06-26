# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: gbravo-f <gbravo-f@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/06/10 09:11:57 by ansebast          #+#    #+#              #
#    Updated: 2025/06/26 20:14:13 by gbravo-f         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CXX = c++
FLAGS = -Wall -Wextra -Werror -g
NAME = webserv
SRC =src/server.cpp src/webserv.cpp src/main.cpp src/generateHttpResponse.cpp src/parseHttpRequest.cpp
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
