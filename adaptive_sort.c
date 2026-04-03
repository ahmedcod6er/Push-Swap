/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive_sort.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahmed <ahmed@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/02 00:08:57 by aalshoub          #+#    #+#             */
/*   Updated: 2026/03/19 00:51:33 by ahmed            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	is_sorted(t_data *data)
{
	t_node	*curr;

	if (!data->a || !data->a->top || data->a->size < 2)
		return (1);
	curr = data->a->top;
	while (curr && curr->next)
	{
		if (curr->index > curr->next->index)
			return (0);
		curr = curr->next;
	}
	return (1);
}

static void	low_disorder_sort(t_data *data)
{
	int	size;
	int	rotations;

	size = data->a->size;
	rotations = 0;
	while (!is_sorted(data) && rotations < size)
	{
		if (data->a->top->index > data->a->top->next->index)
			sa(data->a, data->ops);
		ra(data->a, data->ops);
		rotations++;
	}
	if (!is_sorted(data))
		simple_sort(data->a, data->b, data->ops);
}

static void	run_adaptive(t_data *data)
{
	data->is_explicit = 0;
	data->disorder = compute_disorder(data->a);
	if (data->disorder < 0.2)
	{
		data->strategy = STRATEGY_LOW;
		low_disorder_sort(data);
	}
	else if (data->disorder < 0.5)
	{
		data->strategy = STRATEGY_MEDIUM;
		chunk_sort(data->a, data->b, data->ops);
	}
	else
	{
		data->strategy = STRATEGY_HIGH;
		radix_sort(data->a, data->b, data->ops);
	}
}

static void	run_explicit(t_data *data)
{
	data->is_explicit = 1;
	data->disorder = compute_disorder(data->a);
	if (data->strategy == STRATEGY_SIMPLE)
		simple_sort(data->a, data->b, data->ops);
	else if (data->strategy == STRATEGY_MEDIUM)
		chunk_sort(data->a, data->b, data->ops);
	else if (data->strategy == STRATEGY_COMPLEX)
		radix_sort(data->a, data->b, data->ops);
}

void	adaptive_sort(t_data *data)
{
	if (is_sorted(data))
		return ;
	if (data->strategy == STRATEGY_SIMPLE || data->strategy == STRATEGY_MEDIUM
		|| data->strategy == STRATEGY_COMPLEX)
	{
		run_explicit(data);
		return ;
	}
	if (data->a->size <= 5)
	{
		data->is_explicit = 0;
		data->strategy = STRATEGY_SIMPLE;
		simple_sort(data->a, data->b, data->ops);
		return ;
	}
	run_adaptive(data);
}
