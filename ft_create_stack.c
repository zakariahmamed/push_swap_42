/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_create_stack.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zahmamed <zahmamed@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 19:11:40 by zahmamed          #+#    #+#             */
/*   Updated: 2026/11/21 14:36:34 by zahmamed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_list	*ft_create_stack(t_list *head, t_list *new_node)
{
	t_list	*current;

	current = head;
	if (current == NULL)
	{
		head = new_node;
		return (head);
	}
	ft_add_back(head, new_node);
	return (head);
}
