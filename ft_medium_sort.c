/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_medium_sort.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohadj-a <mohadj-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 15:06:28 by zahmamed          #+#    #+#             */
/*   Updated: 2026/11/27 15:13:06 by mohadj-a         ###   ########.fr       */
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

static void	ft_rotate_b(t_push *data, int pos)
{
	int	len;

	len = ft_nbr_nodes(data->head_b);
	if (pos <= len / 2)
	{
		while (pos-- > 0)
			ft_rb(data);
	}
	else
	{
		while (pos++ < len)
			ft_rrb(data);
	}
}

static void	ft_rebuild_a(t_push *data, int size)
{
	t_list	*current;
	int		pos;

	while (data->head_b)
	{
		current = data->head_b;
		pos = 0;
		while (current && current->rank != size)
		{
			pos++;
			current = current->next;
		}
		ft_rotate_b(data, pos);
		ft_pa(data);
		size--;
	}
}

void	ft_medium_sort(t_push *data)
{
	int	size_bucket;
	int	i;

	if (!data->head_a)
		return ;
	if (ft_nbr_nodes(data->head_a) <= 5)
	{
		ft_skip_sort(data);
		return ;
	}
	ft_set_ranks(data->head_a);
	size_bucket = ft_size_bucket(data);
	i = 0;
	while (data->head_a)
	{
		if (data->head_a->rank / size_bucket == i / size_bucket)
		{
			ft_pb(data);
			i++;
		}
		else
			ft_ra(data);
	}
	ft_rebuild_a(data, i - 1);
}
