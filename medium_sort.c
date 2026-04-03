/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahmed <ahmed@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/03 21:43:29 by aalshoub          #+#    #+#             */
/*   Updated: 2026/03/23 11:54:04 by aalshoub         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_max_pos(t_stack *b)
{
	t_node	*current;
	int		max_idx;
	int		max_pos;
	int		pos;

	current = b->top;
	max_idx = current->index;
	max_pos = 0;
	pos = 0;
	while (current)
	{
		if (current->index > max_idx)
		{
			max_idx = current->index;
			max_pos = pos;
		}
		current = current->next;
		pos++;
	}
	return (max_pos);
}

static void	prepare_back_to_a(t_stack *b, t_ops *ops)
{
	int	pos;
	int	size;

	pos = get_max_pos(b);
	size = b->size;
	if (pos <= size / 2)
	{
		while (pos--)
			rb(b, ops);
	}
	else
	{
		pos = size - pos;
		while (pos--)
			rrb(b, ops);
	}
}

static void	push_to_b(t_stack *a, t_stack *b, t_ops *ops, int range)
{
	int	i;

	i = 0;
	while (a->size > 0)
	{
		if (a->top->index <= i)
		{
			pb(a, b, ops);
			rb(b, ops);
			i++;
		}
		else if (a->top->index <= i + range)
		{
			pb(a, b, ops);
			i++;
		}
		else
			ra(a, ops);
	}
}

void	chunk_sort(t_stack *a, t_stack *b, t_ops *ops)
{
	int	range;

	if (a->size <= 100)
		range = 16;
	else
		range = 33;
	push_to_b(a, b, ops, range);
	while (b->size > 0)
	{
		prepare_back_to_a(b, ops);
		pa(a, b, ops);
	}
}
