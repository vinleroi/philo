# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: aahadji <aahadji@student.s19.be>           +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/11/10 12:00:00 by aahadji           #+#    #+#              #
#    Updated: 2025/11/18 15:24:39 by aahadji          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = philo

# Compiler and flags
CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread -fsanitize=thread
RM = rm -f

# Source files
SRCS = main.c \
       philosopher.c \
       utils.c \
       init.c \
       utils_suite.c \
       monitor.c \
       actions.c

# Object files
OBJS = $(SRCS:.c=.o)

# Header file
HEADER = philo.h

# Colors for output
RED = \033[0;31m
GREEN = \033[0;32m
YELLOW = \033[0;33m
BLUE = \033[0;34m
RESET = \033[0m

# Rules
all: $(NAME)

$(NAME): $(OBJS)
	@echo "$(BLUE)Linking $(NAME)...$(RESET)"
	@$(CC) $(CFLAGS) $(OBJS) -o $(NAME)
	@echo "$(GREEN)✓ $(NAME) compiled successfully!$(RESET)"

%.o: %.c $(HEADER)
	@echo "$(YELLOW)Compiling $<...$(RESET)"
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@echo "$(RED)Cleaning object files...$(RESET)"
	@$(RM) $(OBJS)

fclean: clean
	@echo "$(RED)Removing $(NAME)...$(RESET)"
	@$(RM) $(NAME)

re: fclean all

# Test rules for common scenarios
test: $(NAME)
	@echo "$(BLUE)Running basic test...$(RESET)"
	@./$(NAME) 4 410 200 200

test_no_death: $(NAME)
	@echo "$(BLUE)Running test where no one should die...$(RESET)"
	@./$(NAME) 5 800 200 200

test_one_philo: $(NAME)
	@echo "$(BLUE)Running test with one philosopher...$(RESET)"
	@./$(NAME) 1 800 200 200

test_must_eat: $(NAME)
	@echo "$(BLUE)Running test with must_eat parameter...$(RESET)"
	@./$(NAME) 4 410 200 200 10

# Debug build
debug: CFLAGS += -g -fsanitize=thread
debug: re

.PHONY: all clean fclean re test test_no_death test_one_philo test_must_eat debug