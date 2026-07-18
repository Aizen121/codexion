/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amaazouz <amaazouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/05 16:49:29 by amaazouz          #+#    #+#             */
/*   Updated: 2026/07/16 17:31:27 by amaazouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	is_simulation_active(t_data *data)
{
	int	active;

	pthread_mutex_lock(&data->monitor_mutex);
	active = data->simulation_active;
	pthread_mutex_unlock(&data->monitor_mutex);
	return (active);
}

void	broadcast_all_dongles(t_data *data, t_coder *coders)
{
	int	i;

	(void)coders;
	i = 0;
	while (i < data->config.num_coders)
	{
		pthread_mutex_lock(&data->dongles[i].mutex);
		pthread_cond_broadcast(&data->dongles[i].cond);
		pthread_mutex_unlock(&data->dongles[i].mutex);
		i++;
	}
}

static int	monitor_step(t_data *data, t_coder *coders)
{
	int				idx;
	struct timespec	ts;

	pthread_mutex_lock(&data->monitor_mutex);
	if (coder_burned_out(data, coders, &idx))
	{
		handle_burnout(data, coders, idx);
		return (1);
	}
	if (all_coders_done(data, coders))
	{
		end_simulation(data, coders);
		return (1);
	}
	ts = next_deadline(coders, data);
	pthread_cond_timedwait(&data->monitor_cond, &data->monitor_mutex, &ts);
	pthread_mutex_unlock(&data->monitor_mutex);
	return (0);
}

void	*monitor_routine(void *arg)
{
	t_monitor	*mon;
	t_data		*data;
	t_coder		*coders;

	mon = (t_monitor *)arg;
	data = mon->data;
	coders = mon->coders;
	while (is_simulation_active(data))
	{
		if (monitor_step(data, coders))
			return (NULL);
	}
	return (NULL);
}
