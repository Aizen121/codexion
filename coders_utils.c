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

void	take_dongles(t_coder *me)
{
	if (me->id % 2 == 1)
	{
		take_dongle(me, me->left_dongle);
		take_dongle(me, me->right_dongle);
	}
	else
	{
		take_dongle(me, me->right_dongle);
		take_dongle(me, me->left_dongle);
	}
}

void	release_dongles(t_coder *me)
{
	release_dongle(me->left_dongle);
	release_dongle(me->right_dongle);
}

void	do_compile(t_coder *me, t_data *shared)
{
	pthread_mutex_lock(&shared->monitor_mutex);
	me->last_compile_ms = current_time_ms();
	pthread_mutex_unlock(&shared->monitor_mutex);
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
