/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coders_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amaazouz <amaazouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/13 19:54:44 by amaazouz          #+#    #+#             */
/*   Updated: 2026/07/13 19:54:44 by amaazouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	wait_for_grant(t_coder *me, t_data *shared)
{
	long			deadline;
	struct timespec	ts;

	while (!me->granted && is_simulation_active(shared))
	{
		deadline = dongle_wait_deadline(shared);
		ts.tv_sec = deadline / 1000;
		ts.tv_nsec = (deadline % 1000) * 1000000;
		pthread_cond_timedwait(&shared->event_cond, &shared->event_mutex,
			&ts);
		serve_ready_waiters(shared);
	}
}

void	take_dongles(t_coder *me)
{
	t_data	*shared;
	long	priority;

	shared = me->data;
	priority = dongle_priority(me);
	pthread_mutex_lock(&shared->event_mutex);
	me->granted = 0;
	heap_insert(shared->waiters, priority, me);
	serve_ready_waiters(shared);
	wait_for_grant(me, shared);
	pthread_mutex_unlock(&shared->event_mutex);
	if (me->granted)
		safe_print_pair(me);
}

void	release_dongles(t_coder *me)
{
	t_data	*shared;
	long	now;

	shared = me->data;
	now = current_time_ms();
	pthread_mutex_lock(&shared->event_mutex);
	me->left_dongle->in_use = 0;
	me->left_dongle->last_release_ms = now;
	me->right_dongle->in_use = 0;
	me->right_dongle->last_release_ms = now;
	serve_ready_waiters(shared);
	pthread_cond_broadcast(&shared->event_cond);
	pthread_mutex_unlock(&shared->event_mutex);
}

void	do_compile(t_coder *me, t_data *shared)
{
	safe_print(me, "is compiling");
	coder_sleep(me, shared->config.time_to_compile);
	release_dongles(me);
}

void	do_debug_refactor(t_coder *me, t_data *shared)
{
	safe_print(me, "is debugging");
	coder_sleep(me, shared->config.time_to_debug);
	if (!is_simulation_active(shared))
		return ;
	safe_print(me, "is refactoring");
	coder_sleep(me, shared->config.time_to_refactor);
	pthread_mutex_lock(&shared->monitor_mutex);
	me->compiles_done++;
	pthread_cond_signal(&shared->monitor_cond);
	pthread_mutex_unlock(&shared->monitor_mutex);
}
