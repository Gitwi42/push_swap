/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lcamp <lcamp@student.42lausanne.ch>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 23:08:22 by lcamp             #+#    #+#             */
/*   Updated: 2026/11/27 23:56:58 by lcamp            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	find_in_chunk(t_stack *a, int chunk, int chunk_size)
{
	int	i;

	i = 0;
	while (i < a->size)
	{
		if (a->data[i] / chunk_size == chunk)
			return (i);
		i++;
	}
	return (-1);
}

void	push_chunk(t_push_swap *stack, int chunk, int chunk_size)
{
	int	p;

	p = find_in_chunk(&stack->a, chunk, chunk_size);
	while (p != -1)
	{
		rotate_to_top(stack, p);
		ps_pb(stack);
		p = find_in_chunk(&stack->a, chunk, chunk_size);
	}
}

void	push_all_chunks(t_push_swap *stack, int chunk_size)
{
	int	nb_chunks;
	int	chunk;

	nb_chunks = (stack->a.size + chunk_size - 1) / chunk_size;
	chunk = 0;
	while (chunk < nb_chunks)
	{
		push_chunk(stack, chunk, chunk_size);
		chunk++;
	}
}

int	find_max_index(t_stack *a)
{
	int	i;
	int	max;

	i = 1;
	max = 0;
	if (a->size <= 0)
		return (0);
	while (i < a->size)
	{
		if (a->data[i] > a->data[max])
			max = i;
		i++;
	}
	return (max);
}

void	rotate_to_top_b(t_push_swap *stack, int p)
{
	int	count;

	if (p <= (stack->b.size - p))
	{
		count = p;
		while (count)
		{
			ps_rb(stack);
			count--;
		}
	}
	else
	{
		count = stack->b.size - p;
		while (count)
		{
			ps_rrb(stack);
			count--;
		}
	}
}

