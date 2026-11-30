/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhinojos <mhinojos@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 18:07:19 by mhinojos          #+#    #+#             */
/*   Updated: 2026/11/30 19:04:30 by mhinojos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	init_bench(t_push_swap *a)
{
	ft_bzero(&a->bench, sizeof(a->bench));
}

static int	count_ops(t_bench bench)
{
	int	ops;

	ops = bench.sa;
	ops += bench.sb;
	ops += bench.ss;
	ops += bench.pa;
	ops += bench.pb;
	ops += bench.ra;
	ops += bench.rb;
	ops += bench.rr;
	ops += bench.rra;
	ops += bench.rrb;
	ops += bench.rrr;
	return (ops);
}

static void	print_disorder(t_bench bench)
{
	int	disorder;

	disorder = (int)(bench.disorder * 10000 + 0.5);
	ft_putstr_fd("[bench] disorder: ", 2);
	ft_putnbr_fd(disorder / 100, 2);
	ft_putchar_fd('.', 2);
	if (disorder % 100 < 10)
		ft_putnbr_fd(0, 2);
	ft_putnbr_fd(disorder % 100, 2);
	ft_putstr_fd("%\n", 2);
}

static void	print_ops(t_bench bench)
{
	ft_putstr_fd("[bench]", 2);
	ft_putstr_fd(" sa: ", 2);
	ft_putnbr_fd(bench.sa, 2);
	ft_putstr_fd(" sb: ", 2);
	ft_putnbr_fd(bench.sb, 2);
	ft_putstr_fd(" ss: ", 2);
	ft_putnbr_fd(bench.ss, 2);
	ft_putstr_fd(" pa: ", 2);
	ft_putnbr_fd(bench.pa, 2);
	ft_putstr_fd(" pb: ", 2);
	ft_putnbr_fd(bench.pb, 2);
	ft_putstr_fd("\n[bench]", 2);
	ft_putstr_fd(" ra: ", 2);
	ft_putnbr_fd(bench.ra, 2);
	ft_putstr_fd(" rb: ", 2);
	ft_putnbr_fd(bench.rb, 2);
	ft_putstr_fd(" rr: ", 2);
	ft_putnbr_fd(bench.rr, 2);
	ft_putstr_fd(" rra: ", 2);
	ft_putnbr_fd(bench.rra, 2);
	ft_putstr_fd(" rrb: ", 2);
	ft_putnbr_fd(bench.rrb, 2);
	ft_putstr_fd(" rrr: ", 2);
	ft_putnbr_fd(bench.rrr, 2);
	ft_putchar_fd('\n', 2);
}

void	print_bench(t_bench bench)
{
	int	ops;

	ops = count_ops(bench);
	print_disorder(bench);
	if (bench.algo == ALGO_COMPLEX)
		ft_putstr_fd("[bench] strategy: Complex / O(n log n)\n", 2);
	else if (bench.algo == ALGO_MEDIUM)
		ft_putstr_fd("[bench] strategy: Medium / O(n √ n)\n", 2);
	else
		ft_putstr_fd("[bench] strategy: Simple / O(n2)\n", 2);
	ft_putstr_fd("[bench] total_ops:   ", 2);
	ft_putnbr_fd(ops, 2);
	ft_putchar_fd('\n', 2);
	print_ops(bench);
}
