/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amaazouz <amaazouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/08 19:45:21 by amaazouz          #+#    #+#             */
/*   Updated: 2026/07/08 19:45:22 by amaazouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	heap_swap(t_heap *h, int a, int b)
{
	t_heap_node	tmp;

	tmp = h->nodes[a];
	h->nodes[a] = h->nodes[b];
	h->nodes[b] = tmp;
}

void	heap_shift_up(t_heap *h, int i)
{
	int	parent;

	while (i > 0)
	{
		parent = (i - 1) / 2;
		if (h->nodes[i].priority < h->nodes[parent].priority)
		{
			heap_swap(h, i, parent);
			i = parent;
		}
		else
			break ;
	}
}

void	heap_shift_down(t_heap *h, int i)
{
	int	left;
	int	right;
	int	smallest;

	while (1)
	{
		smallest = i;
		left = 2 * i + 1;
		right = 2 * i + 2;
		if (left < h->size
			&& h->nodes[left].priority < h->nodes[smallest].priority)
			smallest = left;
		if (right < h->size
			&& h->nodes[right].priority < h->nodes[smallest].priority)
			smallest = right;
		if (smallest == i)
			break ;
		heap_swap(h, i, smallest);
		i = smallest;
	}
}
