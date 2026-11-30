/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhinojos <mhinojos@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/30 03:01:04 by mhinojos          #+#    #+#             */
/*   Updated: 2026/11/30 19:07:09 by mhinojos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <limits.h>
#include <unistd.h>

static int	checkoverflow(long nb, int next, int isnegative)
{
	long	limit;

	limit = INT_MAX;
	if (isnegative == -1)
		limit = limit + 1;
	if ((limit - next) / 10 < nb)
		return (0);
	return (1);
}

int	satoi(char *str, int *result)
{
	int		i;
	int		isnegative;
	long	longresult;

	i = 0;
	longresult = 0;
	isnegative = 1;
	if (!str[i] || ((str[i] == '-' || str[i] == '+') && !str[i + 1]))
		return (0);
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i++] == '-')
			isnegative = -1;
	}
	while (str[i] && (str[i] >= '0' && str[i] <= '9'))
	{
		if (!checkoverflow(longresult, str[i] - '0', isnegative))
			return (0);
		longresult = longresult * 10 + (str[i++] - '0');
	}
	if (str[i] && (str[i] < '0' || str[i] > '9'))
		return (0);
	(*result) = (int)(longresult * isnegative);
	return (1);
}

static int	fillstack(int *data, int size, char **argv, int start)
{
	int	i;
	int	j;
	int	value;

	i = 0;
	while (i < size - start)
	{
		if (!satoi(argv[start + i], &value))
			return (0);
		j = 0;
		while (j < i)
		{
			if (data[j] == value)
				return (0);
			j++;
		}
		data[i++] = value;
	}
	return (1);
}

static int	init_stack(t_push_swap *stack, int argc, int start)
{
	if (start == argc)
		return (0);
	(*stack).a.data = malloc (sizeof (int) * (argc - start));
	if (!(*stack).a.data)
		return (0);
	(*stack).b.data = malloc (sizeof (int) * (argc - start));
	if (!(*stack).b.data)
	{
		free((*stack).a.data);
		return (0);
	}
	(*stack).a.size = argc - start;
	(*stack).b.size = 0;
	return (1);
}

int	main(int argc, char **argv)
{
	t_push_swap	stack;
	t_config	config;
	int			options;
	int			start;

	if (argc < 2)
		return (0);
	init_config(&config);
	init_bench(&stack);
	options = count_options(argv);
	if (options == -1)
		return (write(2, "Error\n", 6), 0);
	start = skip_flags(argc, argv, &config);
	if (init_stack(&stack, argc, start) == 0)
		return (0);
	if (fillstack(stack.a.data, argc, argv, start) == 0)
		return (write(2, "Error\n", 6),
			free(stack.a.data), free(stack.b.data), 0);
	if (!run_strategy(&stack, &config))
		write(2, "Error\n", 6);
	else if (config.bench)
		print_bench(stack.bench);
	free(stack.a.data);
	free(stack.b.data);
	return (0);
}
