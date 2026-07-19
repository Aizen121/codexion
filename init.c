/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amaazouz <amaazouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/13 17:29:40 by amaazouz          #+#    #+#             */
/*   Updated: 2026/07/13 17:29:40 by amaazouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	init_data(t_data *data, t_config *config)
{
	data->config = *config;
	data->simulation_start_ms = current_time_ms();
	data->simulation_active = 1;
	if (pthread_mutex_init(&data->log_mutex, NULL) != 0)
		return (1);
	if (pthread_mutex_init(&data->monitor_mutex, NULL) != 0)
		return (1);
	if (pthread_cond_init(&data->monitor_cond, NULL) != 0)
		return (1);
	return (0);
}

static int	init_one_coder(t_coder *coder, t_data *data, int i)
{
	coder->id = i + 1;
	coder->last_compile_ms = data->simulation_start_ms;
	coder->compiles_done = 0;
	coder->granted = 0;
	coder->data = data;
	coder->left_dongle = &data->dongles[i];
	coder->right_dongle = &data->dongles[(i + 1) % data->config.num_coders];
	if (pthread_mutex_init(&coder->sleep_mutex, NULL) != 0)
		return (1);
	if (pthread_cond_init(&coder->sleep_cond, NULL) != 0)
		return (1);
	return (0);
}

int	init_coder(t_coder **coders, t_data *data)
{
	int	i;

	i = 0;
	*coders = malloc(sizeof(t_coder) * data->config.num_coders);
	if (!*coders)
		return (1);
	while (i < data->config.num_coders)
	{
		if (init_one_coder(&(*coders)[i], data, i) != 0)
			return (1);
		i++;
	}
	return (0);
}
