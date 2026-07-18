/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amaazouz <amaazouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/02 19:23:02 by amaazouz          #+#    #+#             */
/*   Updated: 2026/07/02 19:23:02 by amaazouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	is_number(char *c)
{
	int	i;

	i = 0;
	if (strlen(c) > 10)
		return (0);
	if (!c[i])
		return (0);
	while (c[i] != '\0')
	{
		if (c[i] < '0' || c[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

static int	check_args_format(int ac, char **av)
{
	int	i;

	if (ac != 9)
	{
		fprintf(stderr, "Error: missing arguments\n");
		return (1);
	}
	i = 1;
	while (i <= 7)
	{
		if (is_number(av[i]) == 0)
		{
			fprintf(stderr, "Error: argument %d is not a valid number\n", i);
			return (1);
		}
		i++;
	}
	return (0);
}

static int	fill_config(char **av, t_config *config)
{
	config->num_coders = atoi(av[1]);
	config->time_to_burnout = atoi(av[2]);
	config->time_to_compile = atoi(av[3]);
	config->time_to_debug = atoi(av[4]);
	config->time_to_refactor = atoi(av[5]);
	config->min_compiles = atoi(av[6]);
	config->dongle_cooldown = atoi(av[7]);
	if (config->num_coders <= 0 || config->time_to_burnout <= 0
		|| config->min_compiles <= 0)
	{
		fprintf(stderr, "coders, burnout and min compiles must be > 0\n");
		return (1);
	}
	if (strcmp(av[8], "fifo") == 0)
		config->scheduler = 0;
	else if (strcmp(av[8], "edf") == 0)
		config->scheduler = 1;
	else
	{
		fprintf(stderr, "Error: unknown scheduler\n");
		return (1);
	}
	return (0);
}

int	parse_args(int ac, char **av, t_config *config)
{
	if (check_args_format(ac, av) != 0)
		return (1);
	if (fill_config(av, config) != 0)
		return (1);
	return (0);
}
