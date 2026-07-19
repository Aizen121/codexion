/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_scheduler.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amaazouz <amaazouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/18 20:00:00 by amaazouz          #+#    #+#             */
/*   Updated: 2026/07/18 20:00:00 by amaazouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	serve_ready_waiters(t_data *shared)
{
	t_heap_node	node;
	long		now;
	int			i;

	now = current_time_ms();
	i = 0;
	while (i < shared->config.num_coders)
		shared->claimed[i++] = 0;
	while (!heap_is_empty(shared->waiters))
	{
		node = heap_extract_min(shared->waiters);
		if (pair_ready((t_coder *)node.data, now, shared->claimed))
			grant_pair((t_coder *)node.data);
		else
		{
			claim_unready((t_coder *)node.data, now, shared->claimed);
			heap_insert(shared->pending, node.priority, node.data);
		}
	}
	while (!heap_is_empty(shared->pending))
	{
		node = heap_extract_min(shared->pending);
		heap_insert(shared->waiters, node.priority, node.data);
	}
}

long	dongle_wait_deadline(t_data *shared)
{
	long	now;
	long	best;
	long	candidate;
	int		i;

	now = current_time_ms();
	best = now + 1000;
	i = 0;
	while (i < shared->config.num_coders)
	{
		if (!shared->dongles[i].in_use)
		{
			candidate = shared->dongles[i].last_release_ms
				+ shared->config.dongle_cooldown;
			if (candidate > now && candidate < best)
				best = candidate;
		}
		i++;
	}
	return (best);
}
