/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_s.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohadj-a <mohadj-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 15:21:41 by zahmamed          #+#    #+#             */
/*   Updated: 2026/11/25 00:05:38 by mohadj-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static t_list	*ft_swap(t_list *head)
{
	t_list	*current;

	if (head && head->next)
	{
		current = head;
		head = head->next;
		current->next = head->next;
		head->next = current;
	}
	return (head);
}

void	ft_sa(t_push *data)
{
	data->head_a = ft_swap(data->head_a);
	ft_printf("sa\n");
	data->moves->sa++;
	data->moves->total++;
}

void	ft_sb(t_push *data)
{
	data->head_b = ft_swap(data->head_b);
	ft_printf("sb\n");
	data->moves->sb++;
	data->moves->total++;
}

void	ft_ss(t_push *data)
{
	if ((data->head_a && data->head_a->next) || (data->head_b
			&& data->head_b->next))
	{
		data->head_a = ft_swap(data->head_a);
		data->head_b = ft_swap(data->head_b);
		ft_printf("ss\n");
		data->moves->ss++;
		data->moves->total++;
	}
}
