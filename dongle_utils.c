/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amaazouz <amaazouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/13 17:23:48 by amaazouz          #+#    #+#             */
/*   Updated: 2026/07/13 17:23:48 by amaazouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	dongle_priority(t_coder *me)
{
	long	deadline;
	long	elapsed;

	if (me->data->config.scheduler == 0)
		return (current_time_ms());
	deadline = me->last_compile_ms + me->data->config.time_to_burnout;
	elapsed = current_time_ms() - me->data->simulation_start_ms;
	return (deadline * 100000000L + me->compiles_done * 10000000L + elapsed);
}

int	dongle_free(t_dongle *d, long now, long cooldown)
{
	if (d->in_use)
		return (0);
	return (now - d->last_release_ms >= cooldown);
}

int	pair_ready(t_coder *c, long now, int *claimed)
{
	long	cooldown;
	int		li;
	int		ri;

	if (c->left_dongle == c->right_dongle)
		return (0);
	cooldown = c->data->config.dongle_cooldown;
	li = c->left_dongle - c->data->dongles;
	ri = c->right_dongle - c->data->dongles;
	if (!dongle_free(c->left_dongle, now, cooldown) || claimed[li])
		return (0);
	if (!dongle_free(c->right_dongle, now, cooldown) || claimed[ri])
		return (0);
	return (1);
}

void	grant_pair(t_coder *c)
{
	pthread_mutex_lock(&c->data->monitor_mutex);
	c->last_compile_ms = current_time_ms();
	pthread_mutex_unlock(&c->data->monitor_mutex);
	c->left_dongle->in_use = 1;
	c->right_dongle->in_use = 1;
	c->granted = 1;
}

void	claim_unready(t_coder *c, long now, int *claimed)
{
	long	cooldown;

	cooldown = c->data->config.dongle_cooldown;
	if (dongle_free(c->left_dongle, now, cooldown))
		claimed[(int)(c->left_dongle - c->data->dongles)] = 1;
	if (dongle_free(c->right_dongle, now, cooldown))
		claimed[(int)(c->right_dongle - c->data->dongles)] = 1;
}
