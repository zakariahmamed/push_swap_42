/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_sort_simple.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohadj-a <mohadj-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 15:06:12 by zahmamed          #+#    #+#             */
/*   Updated: 2026/11/27 14:16:47 by mohadj-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
#include "push_swap.h"

void	ft_sort_simple(t_push *data)
{
    t_list *current;
    t_list *next;
    t_list *pos_min;

    if(ft_nbr_nodes(data->head_a) <= 5)
    {
        ft_skip_sort(data);
        return ;
    }
    current = data-> head_a;
    next = data->head_a->next;
    pos_min = data-> head_a;
    while(current)
    {
        while(next)
        {
            if(pos_min->content > next->content)
                pos_min = next;
            next = next->next;
        }
        while(!(pos_min == data->head_a)){
                if(ft_size_pos(data, pos_min) <= ft_size_stack(data) / 2)
                {
                    ft_ra(data);
                }
                else
                {
                    ft_rra(data);
                }
        }
        ft_pb(data);
        if(!data->head_a)
            break ;
        current = data->head_a;
        next =  data->head_a->next;
        pos_min = data->head_a;
    }
    while(data -> head_b){
        ft_pa(data);
    }
}
*/

#include "push_swap.h"

static t_list	*ft_find_min(t_list *head)
{
	t_list	*current;
	t_list	*pos_min;

	pos_min = head;
	current = head->next;
	while (current)
	{
		if (current->content < pos_min->content)
			pos_min = current;
		current = current->next;
	}
	return (pos_min);
}

static void	ft_rotate_min(t_push *data, t_list *pos_min)
{
	int	pos;
	int	size;

	pos = ft_size_pos(data, pos_min);
	size = ft_size_stack(data);
	while (data->head_a != pos_min)
	{
		if (pos <= size / 2)
			ft_ra(data);
		else
			ft_rra(data);
	}
}

void	ft_sort_simple(t_push *data)
{
	t_list	*pos_min;

	if (ft_nbr_nodes(data->head_a) <= 5)
	{
		ft_skip_sort(data);
		return ;
	}
	while (data->head_a)
	{
		pos_min = ft_find_min(data->head_a);
		ft_rotate_min(data, pos_min);
		ft_pb(data);
	}
	while (data->head_b)
		ft_pa(data);
}
