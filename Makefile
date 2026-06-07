# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: ebin-ahm <ebin-ahm@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/04/18 16:26:00 by ebin-ahm          #+#    #+#              #
#    Updated: 2026/05/07 22:05:01 by ebin-ahm         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME    = so_long

CC      = cc
CFLAGS  = -Wall -Wextra -Werror

SRCS    = main.c \
          map_parser.c \
          map_validator.c \
          flood_fill.c \
          render.c \
          init.c \
		  movement.c \
          utils/ft_strlen.c \
          utils/ft_strdup.c \
          utils/ft_split.c \
          utils/ft_strncmp.c \
          utils/ft_putstr_fd.c \
          utils/ft_itoa.c \
          utils/ft_strjoin.c \
          utils/get_next_line.c \
          utils/ft_memcpy.c \
		  utils/ft_memset.c

OBJS    = $(SRCS:.c=.o)

MLX_DIR = minilibx-linux
MLX     = $(MLX_DIR)/libmlx.a
MLX_FLAGS = -L$(MLX_DIR) -lmlx -lX11 -lXext

INC     = -I./include -I$(MLX_DIR)

all: $(NAME)

$(NAME): $(MLX) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(MLX_FLAGS) -o $(NAME)

$(MLX):
	make -C $(MLX_DIR)

%.o: %.c
	$(CC) $(CFLAGS) -I./include -I$(MLX_DIR) -I. -c $< -o $@
clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re