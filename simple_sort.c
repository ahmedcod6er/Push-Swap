/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahmed <ahmed@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/03 21:44:49 by aalshoub          #+#    #+#             */
/*   Updated: 2026/03/19 10:43:05 by ahmed            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	find_min_pos(t_stack *a)
{
	t_node	*current;
	int		min_index;
	int		min_pos;
	int		pos;

	if (!a || !a->top)
		return (0);
	current = a->top;
	min_index = current->index;
	min_pos = 0;
	pos = 0;
	while (current)
	{
		if (current->index < min_index)
		{
			min_index = current->index;
			min_pos = pos;
		}
		current = current->next;
		pos++;
	}
	return (min_pos);
}

static void	move_to_top(t_stack *a, t_ops *ops, int pos)
{
	int	size;

	size = a->size;
	if (pos <= size / 2)
	{
		while (pos--)
			ra(a, ops);
	}
	else
	{
		pos = size - pos;
		while (pos--)
			rra(a, ops);
	}
}

static void	push_all_to_b(t_stack *a, t_stack *b, t_ops *ops)
{
	int	min_pos;

	while (a->size > 3)
	{
		min_pos = find_min_pos(a);
		move_to_top(a, ops, min_pos);
		pb(a, b, ops);
	}
}

static void	sort_three(t_stack *a, t_ops *ops)
{
	int	top;
	int	mid;
	int	bot;

	top = a->top->index;
	mid = a->top->next->index;
	bot = a->bottom->index;
	if (top > mid && top < bot)
		sa(a, ops);
	else if (top > mid && mid > bot)
	{
		sa(a, ops);
		rra(a, ops);
	}
	else if (top > mid && top > bot && mid < bot)
		ra(a, ops);
	else if (top < mid && mid > bot && top < bot)
	{
		sa(a, ops);
		ra(a, ops);
	}
	else if (top < mid && mid > bot && top > bot)
		rra(a, ops);
}

void	simple_sort(t_stack *a, t_stack *b, t_ops *ops)
{
	if (!a || !b || !ops)
		return ;
	if (a->size == 2)
	{
		if (a->top->index > a->bottom->index)
			sa(a, ops);
		return ;
	}
	push_all_to_b(a, b, ops);
	sort_three(a, ops);
	while (b->size > 0)
		pa(a, b, ops);
}
