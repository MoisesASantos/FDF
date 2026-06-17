# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mosantos <marvin@42.fr>                    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/09/16 19:30:32 by mosantos          #+#    #+#              #
#    Updated: 2025/09/16 19:30:35 by mosantos         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC = cc
CFLAGS = -Wall -Wextra -Werror -g -Iincludes
NAME = fdf
LIBFT_DIR = ./includes/libft
LIBFT = $(LIBFT_DIR)/libft.a
SRC_DIR = ./src
MLX_DIR = ./minilibx-linux/
MLX_LIB = ./minilibx-linux/libmlx.a
MLXFLGAS = -Lminilibx-linux -lmlx -lXext -lX11 -lz -lm

SRCS = $(SRC_DIR)/ft_parsing.c \
		$(SRC_DIR)/ft_parsing2.c \
		$(SRC_DIR)/ft_error.c \
		$(SRC_DIR)/ft_initial.c \
		$(SRC_DIR)/ft_utils.c \
		$(SRC_DIR)/ft_draw.c \
		$(SRC_DIR)/ft_hooks.c \
		main.c

OBJS = $(SRCS:.c=.o)

all: $(NAME)


$(NAME): $(OBJS) $(LIBFT) $(MLX_LIB)
	$(CC) $(CFLAGS) $(OBJS) $(MLXFLGAS) $(LIBFT) -lm -o $(NAME)

$(LIBFT):
	@make -s -C $(LIBFT_DIR)

$(MLX_LIB):
	@make -s -C $(MLX_DIR)

clean:
	rm -f $(OBJS)
	@make -s -C $(LIBFT_DIR) clean
	@make -s -C $(MLX_DIR) clean

fclean: clean
	rm -f $(NAME)
	@make -s -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re
