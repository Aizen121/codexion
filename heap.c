/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amaazouz <amaazouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/08 19:45:21 by amaazouz          #+#    #+#             */
/*   Updated: 2026/07/18 10:40:38 by amaazouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

t_heap	*new_heap(int capacity)
{
	t_heap	*h;

	h = malloc(sizeof(t_heap));
	if (!h)
		return (NULL);
	h->nodes = malloc(sizeof(t_heap_node) * capacity);
	if (!h->nodes)
	{
		free(h);
		return (NULL);
	}
	h->size = 0;
	h->capacity = capacity;
	return (h);
}

void	heap_insert(t_heap *h, long priority, void *data)
{
	if (h->size >= h->capacity)
		return ;
	h->nodes[h->size].priority = priority;
	h->nodes[h->size].data = data;
	h->size++;
	heap_shift_up(h, h->size - 1);
}

t_heap_node	heap_extract_min(t_heap *h)
{
	t_heap_node	min;

	min = h->nodes[0];
	h->nodes[0] = h->nodes[h->size - 1];
	h->size--;
	heap_shift_down(h, 0);
	return (min);
}

int	heap_is_empty(t_heap *h)
{
	return (h->size == 0);
}

void	heap_destroy(t_heap *h)
{
	free(h->nodes);
	free(h);
}
