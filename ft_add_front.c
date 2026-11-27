/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_add_front.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zahmamed <zahmamed@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 15:16:54 by zahmamed          #+#    #+#             */
/*   Updated: 2026/11/20 15:30:11 by zahmamed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_list	*ft_add_front(t_list *head, t_list *new_node)
{
	if (!new_node)
		return (NULL);
	new_node->next = head;
	head = new_node;
	return (head);
}
