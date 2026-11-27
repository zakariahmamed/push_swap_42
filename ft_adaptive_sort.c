/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_adaptive_sort.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohadj-a <mohadj-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 12:35:00 by mohadj-a          #+#    #+#             */
/*   Updated: 2026/11/24 12:35:12 by mohadj-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

double	ft_disorder(t_list *head)
{
	t_list		*current;
	t_list		*next;
	long long	count;
	long long	size;

	size = ft_nbr_nodes(head);
	if (size < 2)
		return (0.0);
	count = 0;
	current = head;
	while (current)
	{
		next = current->next;
		while (next)
		{
			if (current->content > next->content)
				count++;
			next = next->next;
		}
		current = current->next;
	}
	return ((double)count / (size * (size - 1) / 2));
}

void	ft_adaptive_sort(t_push *data)
{
	double	disorder;

	disorder = ft_disorder(data->head_a);
	if (disorder < 0.2)
		ft_sort_simple(data);
	else if (disorder < 0.5)
		ft_medium_sort(data);
	else
		ft_complex_sort(data);
}
