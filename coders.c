/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coders.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amaazouz <amaazouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/13 19:54:44 by amaazouz          #+#    #+#             */
/*   Updated: 2026/07/13 19:54:44 by amaazouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	coder_sleep(t_coder *me, long duration_ms)
{
	struct timespec	ts;
	long			target;

	target = current_time_ms() + duration_ms;
	ts.tv_sec = target / 1000;
	ts.tv_nsec = (target % 1000) * 1000000;
	pthread_mutex_lock(&me->sleep_mutex);
	while (is_simulation_active(me->data)
		&& current_time_ms() < target)
		pthread_cond_timedwait(&me->sleep_cond, &me->sleep_mutex, &ts);
	pthread_mutex_unlock(&me->sleep_mutex);
}

void	*coder_routine(void *arg)
{
	t_coder	*me;
	t_data	*shared;

	me = (t_coder *)arg;
	shared = me->data;
	while (is_simulation_active(shared)
		&& me->compiles_done < shared->config.min_compiles)
	{
		take_dongles(me);
		if (!is_simulation_active(shared))
		{
			release_dongles(me);
			break ;
		}
		do_compile(me, shared);
		if (!is_simulation_active(shared))
			break ;
		do_debug_refactor(me, shared);
	}
	return (NULL);
}
