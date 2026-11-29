/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lcamp <lcamp@student.42lausanne.ch>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 14:05:38 by lcamp             #+#    #+#             */
/*   Updated: 2026/11/28 00:01:36 by lcamp            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Renvoie le nombre de valeurs plus petites que data[i] (son rang). */
int	get_rank(t_stack *a, int i)
{
	int	rank;
	int	j;

	rank = 0;
	j = 0;
	while (j < a->size)
	{
		if (a->data[j] < a->data[i])
			rank++;
		j++;
	}
	return (rank);
}

/* Remplace chaque valeur de la pile par son rang (0 a n-1). */
int	compute_ranks(t_stack *a)
{
	int	*ranks;
	int	i;

	ranks = malloc(sizeof(int) * a->size);
	if (!ranks)
		return (0);
	i = 0;
	while (i < a->size)
	{
		ranks[i] = get_rank(a, i);
		i++;
	}
	i = 0;
	while (i < a->size)
	{
		a->data[i] = ranks[i];
		i++;
	}
	free(ranks);
	return (1);
}

/* Racine carree entiere de n (plus grand k tel que k * k <= n). */
int	int_sqrt(int n)
{
	int	j;

	j = 0;
	while (((j + 1) * (j + 1)) <= n)
		j++;
	return (j);
}

/* Taille d'un chunk : environ sqrt(n), arrondie vers le haut, minimum 1. */
int	get_chunk_size(int n)
{
	int	nb_chunks;

	nb_chunks = int_sqrt(n);
	if (nb_chunks == 0)
		return (1);
	return ((n + nb_chunks - 1) / nb_chunks);
}
