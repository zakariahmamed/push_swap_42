/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_push.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zahmamed <zahmamed@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 15:18:11 by zahmamed          #+#    #+#             */
/*   Updated: 2026/11/21 14:43:15 by zahmamed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_list	*ft_push(t_list *src, t_list *dest)
{
	t_list	*new_dest;

	if (!src)
		return (NULL);
	new_dest = ft_add_front(dest, src);
	if (!new_dest)
		return (NULL);
	return (new_dest);
}
