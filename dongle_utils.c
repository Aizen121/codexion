/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amaazouz <amaazouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/13 17:23:48 by amaazouz          #+#    #+#             */
/*   Updated: 2026/07/18 10:39:23 by amaazouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	dongle_priority(t_coder *me)
{
	if (me->data->config.scheduler == 0)
		return (current_time_ms());
	return (me->last_compile_ms + me->data->config.time_to_burnout);
}

int	try_take_free(t_dongle *dongle, long cooldown)
{
	long	elapsed;

	if (dongle->in_use || dongle->reserved_for != -1)
		return (0);
	elapsed = current_time_ms() - dongle->last_release_ms;
	if (elapsed < cooldown)
		return (0);
	dongle->in_use = 1;
	return (1);
}

int	wait_cooldown(t_coder *me, t_dongle *dongle)
{
	struct timespec	ts;
	long			target;

	target = dongle->last_release_ms + me->data->config.dongle_cooldown;
	ts.tv_sec = target / 1000;
	ts.tv_nsec = (target % 1000) * 1000000;
	while (is_simulation_active(me->data)
		&& current_time_ms() < target)
		pthread_cond_timedwait(&dongle->cond, &dongle->mutex, &ts);
	return (is_simulation_active(me->data));
}

int	wait_for_turn(t_coder *me, t_dongle *dongle, long priority)
{
	if (dongle->in_use || dongle->reserved_for != -1)
	{
		heap_insert(dongle->waiters, priority, me);
		while (dongle->reserved_for != me->id
			&& is_simulation_active(me->data))
			pthread_cond_wait(&dongle->cond, &dongle->mutex);
		if (!is_simulation_active(me->data))
			return (0);
	}
	else
		dongle->reserved_for = me->id;
	if (!wait_cooldown(me, dongle))
		return (0);
	dongle->reserved_for = -1;
	dongle->in_use = 1;
	return (1);
}
