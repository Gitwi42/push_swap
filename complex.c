/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lcamp <lcamp@student.42lausanne.ch>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 14:05:32 by lcamp             #+#    #+#             */
/*   Updated: 2026/11/27 10:21:07 by lcamp            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_max_bits(int max)
{
	int	bits;

	bits = 0;
	while (max != 0)
	{
		max = max >> 1;
		bits++;
	}
	return (bits);
}

int	radix(t_push_swap *stack)
{
	int	max_bit;
	int	actual_bit;
	int	count;
	int	size;

	actual_bit = 0;
	size = stack->a.size;
	max_bit = get_max_bits(size - 1);
	if (compute_ranks(&stack->a) == 0)
		return (0);
	while (actual_bit < max_bit)
	{
		count = 0;
		while (count++ < size)
		{
			if (((stack->a.data[0] >> actual_bit) & 1) == 0)
				ps_pb(stack);
			else
				ps_ra(stack);
		}
		while (stack->b.size > 0)
			ps_pa(stack);
		actual_bit++;
	}
	return (1);
}
