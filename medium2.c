/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lcamp <lcamp@student.42lausanne.ch>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 23:08:22 by lcamp             #+#    #+#             */
/*   Updated: 2026/11/28 00:02:59 by lcamp            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Position du premier element de a appartenant au chunk, ou -1 s'il n'y en a plus. */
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

/* Pousse dans b tous les elements de a appartenant au chunk donne. */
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

/* Pousse tous les chunks dans b, du plus petit au plus grand. */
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

/* Position du plus grand element de la pile. */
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

/* Amene l'element en position p en haut de b (rb ou rrb, le moins cher). */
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

