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

static void	init_dongle_array(t_data *data, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		data->dongles[i].last_release_ms = 0;
		data->dongles[i].in_use = 0;
		i++;
	}
}

int	init_dongles(t_data *data)
{
	int	n;

	n = data->config.num_coders;
	data->dongles = malloc(sizeof(t_dongle) * n);
	if (!data->dongles)
		return (1);
	init_dongle_array(data, n);
	data->waiters = new_heap(n);
	data->pending = new_heap(n);
	data->claimed = malloc(sizeof(int) * n);
	if (!data->waiters || !data->pending || !data->claimed)
		return (1);
	if (pthread_mutex_init(&data->event_mutex, NULL) != 0)
		return (1);
	if (pthread_cond_init(&data->event_cond, NULL) != 0)
		return (1);
	return (0);
}

void	destroy_dongles(t_data *data)
{
	heap_destroy(data->waiters);
	heap_destroy(data->pending);
	free(data->claimed);
	pthread_mutex_destroy(&data->event_mutex);
	pthread_cond_destroy(&data->event_cond);
	free(data->dongles);
}
