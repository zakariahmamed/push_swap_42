/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_size_stack.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohadj-a <mohadj-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 15:07:40 by zahmamed          #+#    #+#             */
/*   Updated: 2026/11/27 14:48:34 by mohadj-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	ft_size_stack(t_push *data)
{
	t_list	*current;
	int		count;

	count = 0;
	current = data->head_a;
	while (current)
	{
		current = current->next;
		count++;
	}
	return (count);
}

int	ft_size_pos(t_push *data, t_list *pos)
{
	t_list	*current;
	int		count;

	count = 0;
	current = data->head_a;
	while (current && !(current == pos))
	{
		current = current->next;
		count++;
	}
	return (count);
}

int	ft_size_bucket(t_push *data)
{
	int	size_bucket;
	int	size_stack;
	int	i;

	i = 1;
	size_stack = ft_size_stack(data);
	size_bucket = 1;
	while (size_bucket < size_stack)
	{
		i++;
		size_bucket = i * i;
	}
	return (i);
}
