/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: user <user@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/13 17:29:40 by amaazouz          #+#    #+#             */
/*   Updated: 2026/07/19 18:30:15 by user             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	launch_threads(t_coder *coders, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		pthread_create(&coders[i].tid, NULL, coder_routine, &coders[i]);
		i++;
	}
}

static void	join_threads(t_coder *coders, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		pthread_join(coders[i].tid, NULL);
		i++;
	}
}

static void	cleanup(t_data *data, t_coder *coders)
{
	int	i;

	i = 0;
	while (i < data->config.num_coders)
	{
		pthread_mutex_destroy(&coders[i].sleep_mutex);
		pthread_cond_destroy(&coders[i].sleep_cond);
		i++;
	}
	destroy_dongles(data);
	free(coders);
	pthread_mutex_destroy(&data->log_mutex);
	pthread_mutex_destroy(&data->monitor_mutex);
	pthread_cond_destroy(&data->monitor_cond);
}

int	main(int ac, char **av)
{
	t_config	config;
	t_data		data;
	t_coder		*coders;
	t_monitor	monitor;
	pthread_t	monitor_tid;

	if (parse_args(ac, av, &config) != 0)
		return (0);
	if (init_data(&data, &config) != 0)
		return (0);
	if (init_dongles(&data) != 0)
		return (0);
	if (init_coder(&coders, &data) != 0)
		return (0);
	monitor.data = &data;
	monitor.coders = coders;
	if (pthread_create(&monitor_tid, NULL, monitor_routine, &monitor) != 0)
		return (0);
	launch_threads(coders, data.config.num_coders);
	join_threads(coders, data.config.num_coders);
	pthread_join(monitor_tid, NULL);
	cleanup(&data, coders);
	return (0);
}
