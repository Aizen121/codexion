/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amaazouz <amaazouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/13 17:23:48 by amaazouz          #+#    #+#             */
/*   Updated: 2026/07/18 10:39:58 by amaazouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	init_dongles(t_data *data)
{
	int	i;

	data->dongles = malloc(sizeof(t_dongle) * data->config.num_coders);
	if (!data->dongles)
		return (1);
	i = 0;
	while (i < data->config.num_coders)
	{
		if (pthread_mutex_init(&data->dongles[i].mutex, NULL) != 0)
			return (1);
		if (pthread_cond_init(&data->dongles[i].cond, NULL) != 0)
			return (1);
		data->dongles[i].waiters = new_heap(data->config.num_coders);
		if (!data->dongles[i].waiters)
			return (1);
		data->dongles[i].last_release_ms = 0;
		data->dongles[i].in_use = 0;
		data->dongles[i].reserved_for = -1;
		i++;
	}
	return (0);
}

void	destroy_dongles(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->config.num_coders)
	{
		pthread_mutex_destroy(&data->dongles[i].mutex);
		pthread_cond_destroy(&data->dongles[i].cond);
		heap_destroy(data->dongles[i].waiters);
		i++;
	}
	free(data->dongles);
}

void	take_dongle(t_coder *me, t_dongle *dongle)
{
	long	priority;
	int		granted;

	priority = dongle_priority(me);
	pthread_mutex_lock(&dongle->mutex);
	if (try_take_free(dongle, me->data->config.dongle_cooldown))
		granted = 1;
	else
		granted = wait_for_turn(me, dongle, priority);
	pthread_mutex_unlock(&dongle->mutex);
	if (granted)
		safe_print(me, "has taken a dongle");
}

void	release_dongle(t_dongle *dongle)
{
	t_heap_node	next;
	t_coder		*next_coder;

	pthread_mutex_lock(&dongle->mutex);
	dongle->in_use = 0;
	dongle->last_release_ms = current_time_ms();
	if (!heap_is_empty(dongle->waiters))
	{
		next = heap_extract_min(dongle->waiters);
		next_coder = (t_coder *)next.data;
		dongle->reserved_for = next_coder->id;
		pthread_cond_broadcast(&dongle->cond);
	}
	pthread_mutex_unlock(&dongle->mutex);
}
