/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahmed <ahmed@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/26 15:38:20 by aalshoub          #+#    #+#             */
/*   Updated: 2026/03/20 22:20:36 by ahmed            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	count_pairs(t_stack *a, int *mistakes, int *total)
{
	t_node	*node_i;
	t_node	*node_j;

	node_i = a->top;
	while (node_i)
	{
		node_j = node_i->next;
		while (node_j)
		{
			(*total)++;
			if (node_i->index > node_j->index)
				(*mistakes)++;
			node_j = node_j->next;
		}
		node_i = node_i->next;
	}
}

double	compute_disorder(t_stack *a)
{
	int	mistakes;
	int	total;

	if (!a || a->size < 2)
		return (0.0);
	mistakes = 0;
	total = 0;
	count_pairs(a, &mistakes, &total);
	return ((double)mistakes / (double)total);
}
