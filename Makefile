# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mohadj-a <mohadj-a@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/11/20 15:42:32 by zahmamed          #+#    #+#              #
#    Updated: 2026/11/27 15:10:56 by mohadj-a         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = push_swap

CC = cc
CFLAGS = -Wall -Wextra -Werror
CPPFLAGS = -Ift_printf

LIBPRINTF_DIR = ft_printf
LIBPRINTF = $(LIBPRINTF_DIR)/libftprintf.a

SRCS = ft_add_back.c ft_add_front.c ft_check_atoi.c \
       ft_check_dup.c ft_count_bench.c ft_count_flags.c \
       ft_create_node.c ft_create_stack.c ft_free_all.c \
       ft_isbench.c ft_isflag.c ft_nbr_nodes.c \
       ft_parse_args.c ft_p.c  \
       ft_push.c ft_putstr_fd.c ft_r.c ft_read_flag.c \
       ft_rr.c ft_s.c ft_special_check.c ft_strcmp.c \
       push_swap.c ft_medium_sort.c \
       ft_get_sort.c ft_sort_simple.c ft_size_stack.c \
       ft_init_moves.c ft_complex_sort.c ft_adaptive_sort.c \
       ft_bench.c ft_is_sorted.c ft_skip_sort.c

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS) $(LIBPRINTF)
	$(CC) $(CFLAGS) $(OBJS) $(LIBPRINTF) -o $(NAME)

$(LIBPRINTF): FORCE
	$(MAKE) -C $(LIBPRINTF_DIR) all

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)
	$(MAKE) -C $(LIBPRINTF_DIR) clean

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C $(LIBPRINTF_DIR) fclean

re: fclean
	$(MAKE) all

FORCE:

.PHONY: all clean fclean re FORCE

