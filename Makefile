# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: nhussene <nhussene@learner.42.tech>        +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/11/30 08:48:29 by vsimonpi          #+#    #+#              #
#    Updated: 2026/12/03 13:26:42 by nhussene         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		= push_swap

CC			= cc
CFLAGS		= -Wall -Wextra -Werror

LIBFT_DIR	= libft
LIBFT		= $(LIBFT_DIR)/libft.a

SRCS		= main.c \
		  swap.c \
		  push.c \
		  rotate.c \
		  rev_rotate.c \
		  errors.c \
		  options.c \
		  check.c \
		  parse.c \
		  disorder.c \
		  push_swap_utils.c \
		  rank.c \
		  sort_complex.c \
		  sort_medium.c \
		  sort_simple.c \
		  bench.c \
		  sort_small.c \

OBJS		= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(LIBFT) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

$(LIBFT): FORCE
	@$(MAKE) --no-print-directory -C $(LIBFT_DIR)

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) -I $(LIBFT_DIR) -c $< -o $@

clean:
	@$(MAKE) --no-print-directory -C $(LIBFT_DIR) clean
	rm -f $(OBJS)

fclean: clean
	@$(MAKE) --no-print-directory -C $(LIBFT_DIR) fclean
	rm -f $(NAME)

re: fclean all

FORCE:

.PHONY: all clean fclean re FORCE