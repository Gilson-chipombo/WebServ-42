# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: dgermano <dgermano@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/06/10 09:11:57 by ansebast          #+#    #+#              #
#    Updated: 2025/08/01 12:16:41 by dgermano         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -g -std=c++98 -Iincludes
NAME = webserv
SRC = $(addprefix src/, server.cpp webserv.cpp main.cpp generateHttpResponse.cpp parseHttpRequest.cpp  \
						ServerConfig.cpp utils.cpp handleClients.cpp multiplexing.cpp \
						validateConfig.cpp announcer.cpp)

OBJS = $(SRC:src/%.cpp=build/%.o)
HEADERS = $(addprefix includes/, server.hpp webserv.hpp ServerConfig.hpp Utils.hpp handleClients.hpp \
							announcer.hpp)

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

build/%.o: src/%.cpp $(HEADERS)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -c $< -o $@	

clean:
	rm -rf $(OBJS)

fclean: clean
	rm -rf $(NAME)

re: fclean all

run:
	@./webserv
