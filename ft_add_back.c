/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_add_back.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zahmamed <zahmamed@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 15:17:21 by zahmamed          #+#    #+#             */
/*   Updated: 2026/11/21 14:24:06 by zahmamed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ft_add_back(t_list *head, t_list *new_node)
{
	t_list	*current;

	current = head;
	while (current && current->next != NULL)
	{
		current = current->next;
	}
	current->next = new_node;
	new_node->next = NULL;
}
