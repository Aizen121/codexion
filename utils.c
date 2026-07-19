/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amaazouz <amaazouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/02 19:23:49 by amaazouz          #+#    #+#             */
/*   Updated: 2026/07/18 10:41:38 by amaazouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	current_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000L + tv.tv_usec / 1000L);
}

void	safe_print(t_coder *me, char *state)
{
	long	ts;

	pthread_mutex_lock(&me->data->log_mutex);
	if (!is_simulation_active(me->data)
		&& strcmp(state, "burned out") != 0)
	{
		pthread_mutex_unlock(&me->data->log_mutex);
		return ;
	}
	ts = current_time_ms() - me->data->simulation_start_ms;
	printf("%ld %d %s\n", ts, me->id, state);
	pthread_mutex_unlock(&me->data->log_mutex);
}

void	safe_print_pair(t_coder *me)
{
	long	ts;

	pthread_mutex_lock(&me->data->log_mutex);
	if (!is_simulation_active(me->data))
	{
		pthread_mutex_unlock(&me->data->log_mutex);
		return ;
	}
	ts = current_time_ms() - me->data->simulation_start_ms;
	printf("%ld %d has taken a dongle\n", ts, me->id);
	printf("%ld %d has taken a dongle\n", ts, me->id);
	pthread_mutex_unlock(&me->data->log_mutex);
}
