/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_skip_sort.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohadj-a <mohadj-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 22:24:22 by mohadj-a          #+#    #+#             */
/*   Updated: 2026/11/27 14:52:38 by mohadj-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	ft_two_sort(t_push *data)
{
	ft_sa(data);
}

static void	ft_three_sort(t_push *data)
{
	int	a;
	int	b;
	int	c;

	a = data->head_a->content;
	b = data->head_a->next->content;
	c = data->head_a->next->next->content;
	if (a > b && a > c && c > b)
		ft_ra(data);
	else if (a > b && a > c && c < b)
	{
		ft_ra(data);
		ft_sa(data);
	}
	else if (a < b && a > c)
		ft_rra(data);
	else if (b < a && b < c)
		ft_sa(data);
	else if (b > a && b > c)
	{
		ft_sa(data);
		ft_ra(data);
	}
}

static void	mini_selection(t_list *next, t_list *pos_min, t_push *data, int i)
{
	while (i-- > 0)
	{
		while (next)
		{
			if (pos_min->content > next->content)
				pos_min = next;
			next = next->next;
		}
		while (!(pos_min == data->head_a))
		{
			if (ft_size_pos(data, pos_min) <= ft_size_stack(data) / 2)
				ft_ra(data);
			else
				ft_rra(data);
		}
		ft_pb(data);
		if (!data->head_a)
			break ;
		next = data->head_a->next;
		pos_min = data->head_a;
	}
}

static void	ft_five_sort(t_push *data)
{
	t_list	*next;
	t_list	*pos_min;
	int		i;

	next = data->head_a->next;
	pos_min = data->head_a;
	if (ft_nbr_nodes(data->head_a) == 4)
		i = 1;
	else
		i = 2;
	mini_selection(next, pos_min, data, i);
	ft_three_sort(data);
	while (data->head_b)
	{
		ft_pa(data);
	}
}

void	ft_skip_sort(t_push *data)
{
	if (ft_nbr_nodes(data->head_a) == 2)
	{
		ft_two_sort(data);
		return ;
	}
	else if (ft_nbr_nodes(data->head_a) == 3)
	{
		ft_three_sort(data);
		return ;
	}
	else if (ft_nbr_nodes(data->head_a) == 5 || ft_nbr_nodes(data->head_a) == 4)
	{
		ft_five_sort(data);
		return ;
	}
}
