/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_p.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohadj-a <mohadj-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 15:22:29 by zahmamed          #+#    #+#             */
/*   Updated: 2026/11/26 23:51:49 by mohadj-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ft_pb(t_push *data)
{
	t_list	*current_head;

	if (data->head_a)
	{
		current_head = data->head_a;
		data->head_a = data->head_a->next;
		data->head_b = ft_push(current_head, data->head_b);
		ft_printf("pb\n");
		data->moves->pb++;
		data->moves->total++;
	}
}

void	ft_pa(t_push *data)
{
	t_list	*current_head;

	if (data->head_b)
	{
		current_head = data->head_b;
		data->head_b = data->head_b->next;
		data->head_a = ft_push(current_head, data->head_a);
		ft_printf("pa\n");
		data->moves->pa++;
		data->moves->total++;
	}
}
