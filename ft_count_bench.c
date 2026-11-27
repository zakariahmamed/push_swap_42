/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_count_bench.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zahmamed <zahmamed@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 15:13:46 by zahmamed          #+#    #+#             */
/*   Updated: 2026/11/21 14:30:49 by zahmamed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	ft_count_bench(char **list_arg)
{
	int	i;
	int	c_b;

	i = 1;
	c_b = 0;
	while (list_arg[i])
	{
		if (ft_isbench(list_arg[i]))
			c_b++;
		i++;
	}
	return (c_b);
}
