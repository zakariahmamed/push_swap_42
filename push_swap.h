/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohadj-a <mohadj-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 19:14:48 by zahmamed          #+#    #+#             */
/*   Updated: 2026/11/27 15:11:11 by mohadj-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include "ft_printf.h"
# include <limits.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

typedef struct s_list
{
	int				content;
	int				rank;
	struct s_list	*next;
}					t_list;

typedef struct s_move
{
	int				sa;
	int				sb;
	int				ss;
	int				pa;
	int				pb;
	int				ra;
	int				rb;
	int				rr;
	int				rra;
	int				rrb;
	int				rrr;
	int				total;
}					t_move;

typedef struct s_push
{
	t_list			*head_a;
	t_list			*head_b;
	t_move			*moves;
	double			disorder;
	int				strg;
	int				bench;
}					t_push;

int					push_swap(int argc, char **argv);
int					ft_special_check(char *tab);
void				ft_putstr_fd(int fd, char *str);
t_list				*ft_create_stack(t_list *head, t_list *new_node);
t_list				*ft_create_node(int content);
int					*ft_check_atoi(char *tab, int *dest);
int					ft_check_dup(t_list *head, int n);
void				ft_free_all(t_list *head, t_list *new_node);
int					ft_isflag(char *arg);
t_list				*ft_parse_args(char *str, t_list *head_a);
int					ft_count_bench(char **list_arg);
int					ft_isbench(char *flag);
int					ft_read_flag(char *flag);
int					ft_count_flags(char **list_arg);
int					ft_strcmp(char *str1, char *str2);
int					ft_nbr_nodes(t_list *head);
t_list				*ft_add_front(t_list *head, t_list *new_node);
t_list				*ft_push(t_list *src, t_list *dest);
void				ft_add_back(t_list *head, t_list *new_node);
void				ft_sa(t_push *data);
void				ft_sb(t_push *data);
void				ft_pb(t_push *data);
void				ft_pa(t_push *data);
void				ft_ra(t_push *data);
void				ft_rb(t_push *data);
void				ft_rr(t_push *data);
void				ft_rra(t_push *data);
void				ft_rrb(t_push *data);
void				ft_medium_sort(t_push *data);
void				ft_sort_simple(t_push *data);
int					ft_size_stack(t_push *data);
int					ft_size_pos(t_push *data, t_list *pos);
int					ft_size_bucket(t_push *data);
void				ft_get_sort(t_push *data);
t_move				ft_init_moves(void);
void				ft_complex_sort(t_push *data);
void				ft_adaptive_sort(t_push *data);
void				ft_print_bench(t_push *data);
double				ft_disorder(t_list *head);
int					ft_is_sorted(t_push *data);
void				ft_skip_sort(t_push *data);
#endif