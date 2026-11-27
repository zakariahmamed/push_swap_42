/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_get_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohadj-a <mohadj-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 11:15:32 by zahmamed          #+#    #+#             */
/*   Updated: 2026/11/24 17:16:04 by mohadj-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ft_get_sort(t_push *data)
{
	if (!ft_is_sorted(data))
	{
		if (data->strg == 1)
			ft_sort_simple(data);
		else if (data->strg == 2)
			ft_medium_sort(data);
		else if (data->strg == 3)
			ft_complex_sort(data);
		else
			ft_adaptive_sort(data);
	}
}
