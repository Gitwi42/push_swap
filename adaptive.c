/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lcamp <lcamp@student.42lausanne.ch>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 14:05:29 by lcamp             #+#    #+#             */
/*   Updated: 2026/11/28 00:08:39 by lcamp            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_algo	dispatch_algo(double disorder, t_algo algo)
{
	if (algo != ALGO_ADAPTIVE)
		return (algo);
	if (disorder < 0.2)
		return (ALGO_SIMPLE);
	if (disorder < 0.5)
		return (ALGO_MEDIUM);
	return (ALGO_COMPLEX);
}

/* Calcule le desordre, choisit l'algo, lance la strategie. 0 si erreur. */
int	run_strategy(t_push_swap *stack, t_config *config)
{
	stack->bench.disorder = compute_disorder(&stack->a);
	stack->bench.algo = dispatch_algo(stack->bench.disorder, config->algo);
	if (is_sorted(stack->a))
		return (1);
	if (stack->bench.algo == ALGO_SIMPLE)
		simple_sort(stack);
	else if (stack->bench.algo == ALGO_MEDIUM)
		return (medium_sort(stack));
	else if (stack->bench.algo == ALGO_COMPLEX)
		return (radix(stack));
	return (1);
}
