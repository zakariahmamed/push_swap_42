/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_complex_sort.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohadj-a <mohadj-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 12:20:44 by mohadj-a          #+#    #+#             */
/*   Updated: 2026/11/26 23:44:41 by mohadj-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	ft_set_ranks(t_list *head)
{
	t_list	*current;
	t_list	*cmp;
	int		rank;

	current = head;
	while (current)
	{
		rank = 0;
		cmp = head;
		while (cmp)
		{
			if (cmp->content < current->content)
				rank++;
			cmp = cmp->next;
		}
		current->rank = rank;
		current = current->next;
	}
}

static void	ft_radix_pass(t_push *data, int size, int div)
{
	int	i;
	int	value_bit;

	i = 0;
	while (i < size)
	{
		value_bit = (data->head_a->rank / div) % 2;
		if (value_bit == 0)
			ft_pb(data);
		else if (value_bit == 1 && data->head_a->next)
			ft_ra(data);
		i++;
	}
	while (data->head_b)
		ft_pa(data);
}

static int	ft_rep(t_push *data)
{
	int	size;
	int	rank_max;
	int	count;

	size = ft_nbr_nodes(data->head_a);
	rank_max = size - 1;
	count = 0;
	while (rank_max > 0)
	{
		count++;
		rank_max /= 2;
	}
	return (count);
}

void	ft_complex_sort(t_push *data)
{
	int	size;
	int	div;
	int	rep;

	if (!data->head_a)
		return ;
	if (ft_nbr_nodes(data->head_a) <= 5)
	{
		ft_skip_sort(data);
		return ;
	}
	size = ft_nbr_nodes(data->head_a);
	rep = ft_rep(data);
	ft_set_ranks(data->head_a);
	div = 1;
	while (rep > 0)
	{
		ft_radix_pass(data, size, div);
		rep--;
		if (rep != 0)
			div *= 2;
	}
}
