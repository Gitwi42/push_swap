/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium3.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lcamp <lcamp@student.42lausanne.ch>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:05:31 by lcamp             #+#    #+#             */
/*   Updated: 2026/11/28 00:06:15 by lcamp            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Phase 2 : remet tout b dans a, du plus grand au plus petit. */
void	pull_back(t_push_swap *stack)
{
	int	p;

	while (stack->b.size > 0)
	{
		p = find_max_index(&stack->b);
		rotate_to_top_b(stack, p);
		ps_pa(stack);
	}
}

/* Tri medium : rangs, chunks vers b, puis retour dans a. */
int	medium_sort(t_push_swap *stack)
{
	int	chunk_size;

	if (!compute_ranks(&stack->a))
		return (0);
	chunk_size = get_chunk_size(stack->a.size);
	push_all_chunks(stack, chunk_size);
	pull_back(stack);
	return (1);
}
