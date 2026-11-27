/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_rr.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohadj-a <mohadj-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 18:34:34 by zahmamed          #+#    #+#             */
/*   Updated: 2026/11/27 14:46:08 by mohadj-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static t_list	*reverse_rotate(t_list *head)
{
	t_list	*current;
	t_list	*previous;

	if (head && head->next)
	{
		previous = head;
		current = head->next;
		while (previous && current->next)
		{
			current = current->next;
			previous = previous->next;
		}
		previous->next = NULL;
		head = ft_add_front(head, current);
	}
	return (head);
}

void	ft_rra(t_push *data)
{
	data->head_a = reverse_rotate(data->head_a);
	ft_printf("rra\n");
	data->moves->rra++;
	data->moves->total++;
}

void	ft_rrb(t_push *data)
{
	data->head_b = reverse_rotate(data->head_b);
	ft_printf("rrb\n");
	data->moves->rrb++;
	data->moves->total++;
}

void	ft_rrr(t_push *data)
{
	if ((data->head_a && data->head_a->next) || (data->head_b
			&& data->head_b->next))
	{
		data->head_a = reverse_rotate(data->head_a);
		data->head_b = reverse_rotate(data->head_b);
		data->moves->rrr++;
		data->moves->total++;
		ft_printf("rrr\n");
	}
}
