/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_count_flags.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zahmamed <zahmamed@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 15:12:57 by zahmamed          #+#    #+#             */
/*   Updated: 2026/11/21 14:32:49 by zahmamed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	ft_count_flags(char **list_arg)
{
	int	i;
	int	c_f;

	i = 1;
	c_f = 0;
	while (list_arg[i])
	{
		if (ft_isflag(list_arg[i]))
			c_f++;
		i++;
	}
	return (c_f);
}
