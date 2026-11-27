/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bench.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohadj-a <mohadj-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 12:44:36 by mohadj-a          #+#    #+#             */
/*   Updated: 2026/11/27 14:02:32 by mohadj-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	ft_bench_number(unsigned int n)
{
	char	c;

	if (n >= 10)
		ft_bench_number(n / 10);
	c = '0' + (n % 10);
	write(2, &c, 1);
}

static void	ft_bench_field(char *label, unsigned int n)
{
	ft_putstr_fd(2, label);
	ft_bench_number(n);
}

static void	ft_bench_disorder(double disorder)
{
	unsigned int	value;

	value = (unsigned int)(disorder * 10000.0 + 0.5);
	ft_putstr_fd(2, "[bench] disorder: ");
	ft_bench_number(value / 100);
	ft_putstr_fd(2, ".");
	if (value % 100 < 10)
		ft_putstr_fd(2, "0");
	ft_bench_number(value % 100);
	ft_putstr_fd(2, "%\n");
}

static void	ft_bench_strategy(t_push *data)
{
	int	s;

	s = data->strg;
	ft_putstr_fd(2, "[bench] strategy: ");
	if (s == 0)
		ft_putstr_fd(2, "Adaptive / ");
	else if (s == 1)
		ft_putstr_fd(2, "Simple / ");
	else if (s == 2)
		ft_putstr_fd(2, "Medium / ");
	else
		ft_putstr_fd(2, "Complex / ");
	if (s == 0 && data->disorder < 0.2)
		s = 1;
	else if (s == 0 && data->disorder < 0.5)
		s = 2;
	if (s == 1)
		ft_putstr_fd(2, "O(n^2)\n");
	else if (s == 2)
		ft_putstr_fd(2, "O(n√n)\n");
	else
		ft_putstr_fd(2, "O(n log n)\n");
}

void	ft_print_bench(t_push *data)
{
	t_move	*m;

	if (!data->bench)
		return ;
	m = data->moves;
	ft_bench_disorder(data->disorder);
	ft_bench_strategy(data);
	ft_bench_field("[bench] total_ops: ", m->total);
	ft_putstr_fd(2, "\n");
	ft_bench_field("[bench] sa: ", m->sa);
	ft_bench_field("  sb: ", m->sb);
	ft_bench_field("  ss: ", m->ss);
	ft_bench_field("  pa: ", m->pa);
	ft_bench_field("  pb: ", m->pb);
	ft_putstr_fd(2, "\n");
	ft_bench_field("[bench] ra: ", m->ra);
	ft_bench_field("  rb: ", m->rb);
	ft_bench_field("  rr: ", m->rr);
	ft_bench_field("  rra: ", m->rra);
	ft_bench_field("  rrb: ", m->rrb);
	ft_bench_field("  rrr: ", m->rrr);
	ft_putstr_fd(2, "\n");
}
