/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amaazouz <amaazouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/05 16:49:29 by amaazouz          #+#    #+#             */
/*   Updated: 2026/07/13 17:24:52 by amaazouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

struct timespec	next_deadline(t_coder *coders, t_data *data)
{
	struct timespec	ts;
	long			deadline_ms;
	long			d;
	int				i;

	deadline_ms = LONG_MAX;
	i = 0;
	while (i < data->config.num_coders)
	{
		if (coders[i].compiles_done < data->config.min_compiles)
		{
			d = coders[i].last_compile_ms + data->config.time_to_burnout;
			if (d < deadline_ms)
				deadline_ms = d;
		}
		i++;
	}
	ts.tv_sec = deadline_ms / 1000;
	ts.tv_nsec = (deadline_ms % 1000) * 1000000;
	return (ts);
}

int	coder_burned_out(t_data *data, t_coder *coders, int *idx)
{
	int		i;
	long	elapsed;

	i = 0;
	while (i < data->config.num_coders)
	{
		if (coders[i].compiles_done < data->config.min_compiles)
		{
			elapsed = current_time_ms() - coders[i].last_compile_ms;
			if (elapsed >= data->config.time_to_burnout)
			{
				*idx = i;
				return (1);
			}
		}
		i++;
	}
	return (0);
}

int	all_coders_done(t_data *data, t_coder *coders)
{
	int	i;

	i = 0;
	while (i < data->config.num_coders)
	{
		if (coders[i].compiles_done < data->config.min_compiles)
			return (0);
		i++;
	}
	return (1);
}

void	handle_burnout(t_data *data, t_coder *coders, int idx)
{
	data->simulation_active = 0;
	pthread_mutex_unlock(&data->monitor_mutex);
	safe_print(&coders[idx], "burned out");
	broadcast_all_dongles(data, coders);
}

void	end_simulation(t_data *data, t_coder *coders)
{
	data->simulation_active = 0;
	pthread_mutex_unlock(&data->monitor_mutex);
	broadcast_all_dongles(data, coders);
}
