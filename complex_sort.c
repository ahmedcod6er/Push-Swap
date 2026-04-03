/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_sort.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aalshoub <aalshoub@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/26 15:38:07 by aalshoub          #+#    #+#             */
/*   Updated: 2026/03/02 00:27:49 by aalshoub         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_max_bits(t_stack *a)
{
	t_node	*curr;
	int		max;
	int		bits;

	curr = a->top;
	max = curr->index;
	while (curr)
	{
		if (curr->index > max)
			max = curr->index;
		curr = curr->next;
	}
	bits = 0;
	while ((max >> bits) != 0)
		bits++;
	return (bits);
}

void	radix_sort(t_stack *a, t_stack *b, t_ops *ops)
{
	int	size;
	int	max_bits;
	int	i;
	int	j;

	max_bits = get_max_bits(a);
	i = 0;
	while (i < max_bits)
	{
		size = a->size;
		j = 0;
		while (j++ < size)
		{
			if (((a->top->index >> i) & 1) == 1)
				ra(a, ops);
			else
				pb(a, b, ops);
		}
		while (b->size > 0)
			pa(a, b, ops);
		i++;
	}
}
