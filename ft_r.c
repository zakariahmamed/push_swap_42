/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_r.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohadj-a <mohadj-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 15:23:28 by zahmamed          #+#    #+#             */
/*   Updated: 2026/11/27 14:45:35 by mohadj-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static t_list	*reverse(t_list *head)
{
	t_list	*current;

	if (head && head->next)
	{
		current = head;
		head = head->next;
		ft_add_back(head, current);
	}
	return (head);
}

void	ft_ra(t_push *data)
{
	data->head_a = reverse(data->head_a);
	data->moves->ra++;
	data->moves->total++;
	ft_printf("ra\n");
}

void	ft_rb(t_push *data)
{
	data->head_b = reverse(data->head_b);
	data->moves->rb++;
	data->moves->total++;
	ft_printf("rb\n");
}

void	ft_rr(t_push *data)
{
	if ((data->head_a && data->head_a->next) || (data->head_b
			&& data->head_b->next))
	{
		data->head_a = reverse(data->head_a);
		data->head_b = reverse(data->head_b);
		data->moves->rr++;
		data->moves->total++;
		ft_printf("rr\n");
	}
}
