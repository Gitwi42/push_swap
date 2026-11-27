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
#include "limits.h"

int	*copystack(t_stack a)
{
	int	*tmp;
	int	i;

	tmp = malloc (sizeof (int) * a.size);
	if (!tmp)
		return (0);
	i = 0;
	while (i < a.size)
	{
		tmp[i] = a.data[i];
		i++;
	}
	return (tmp);
}

int	is_found(int *found, int size, int nb)
{
	int	i;

	i = 0;
	while (i < size)
	{
		if (found[i] == nb)
			return (1);
		i++;
	}
	return (0);
}

int	*transform_tmp(int *tmp,t_stack a)
{
	int	index;
	int	valueindex;
	long	value;
	int	rank;
	int	j;
	int	found[a.size];

	rank = 0;
	index = 0;
	j = 0;
	while (rank < a.size)
	{
		index = 0;
		value = INT_MAX + 1;
		while (index < a.size)
		{
			if(a.data[index] < value && is_found(found, j, a.data[index]) == 0)
			{
				value = a.data[index];
				valueindex = index;
			}
			index++;
		}
		if (is_found(found, j, value) == 0)
		{
			found[j++] = tmp[valueindex];
			tmp[valueindex] = rank;	
			rank++;
		}
	}
	return (tmp);
}
