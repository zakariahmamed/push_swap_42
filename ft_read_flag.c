/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_read_flag.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zahmamed <zahmamed@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 19:08:45 by zahmamed          #+#    #+#             */
/*   Updated: 2026/11/21 15:48:35 by zahmamed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	ft_read_flag(char *flag)
{
	if (ft_strcmp(flag, "--simple"))
		return (1);
	else if (ft_strcmp(flag, "--medium"))
		return (2);
	else if (ft_strcmp(flag, "--complex"))
		return (3);
	else
		return (0);
}
