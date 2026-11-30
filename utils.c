/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhinojos <mhinojos@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/03 00:59:17 by lcamp             #+#    #+#             */
/*   Updated: 2026/11/12 01:42:31 by mhinojos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	is_sorted(t_stack lst)
{
	int	i;

	i = 0;
	while (i < lst.size - 1)
	{
		if (lst.data[i] > lst.data[i + 1])
			return (0);
		i++;
	}
	return (1);
}

void	init_options(char **options)
{
	options[0] = "--simple";
	options[1] = "--medium";
	options[2] = "--complex";
	options[3] = "--adaptive";
	options[4] = "--bench";
	options[5] = NULL;
}

int	init_valid(int count, int index)
{
	if (count == 1 && index < 4)
		return (4);
	if (index < 4)
		return (count + 1);
	else
		return (count + 2);
}

int	count_options(char **lst)
{
	int		i;
	int		j;
	int		count;
	char	*options[6];

	i = 1;
	count = 0;
	init_options(options);
	while (lst[i])
	{
		j = 0;
		while (options[j] && ft_strncmp(lst[i], options[j],
				ft_strlen(options[j]) + 1) != 0)
			j++;
		if (options[j] && i == 1 + (count > 0))
			count = init_valid(count, j);
		else if (satoi(lst[i], &j) == 0)
			return (-1);
		i++;
	}
	if (count > 3)
		return (-1);
	if (count > 1)
		return (count - 1);
	return (count);
}

void	init_bench(t_push_swap *a)
{
	ft_bzero(&a->bench, sizeof(a->bench));
}
