# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: dgermano <dgermano@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/06/10 09:11:57 by ansebast          #+#    #+#              #
#    Updated: 2025/06/25 14:47:43 by dgermano         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CXX = c++
FLAGS = -Wall -Wextra -Werror -g
NAME = webserv
SRC = src/main.cpp src/server.cpp src/webserv.cpp 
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
