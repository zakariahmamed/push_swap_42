/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_put_ugd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohadj-a <mohadj-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 10:39:08 by zahmamed          #+#    #+#             */
/*   Updated: 2026/11/25 00:08:44 by mohadj-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_put_ugd(unsigned int n)
{
	int	rtv;
	int	i;
	int	j;
	int	k;

	rtv = 0;
	if (n <= 9)
	{
		i = ft_putchar(n + 48);
		if (i == -1)
			return (-1);
		rtv += i;
	}
	else
	{
		j = ft_put_ugd(n / 10);
		if (j == -1)
			return (-1);
		k = ft_put_ugd(n % 10);
		if (k == -1)
			return (-1);
		rtv += j + k;
	}
	return (rtv);
}
