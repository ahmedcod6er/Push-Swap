/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahmed <ahmed@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/03 21:45:13 by aalshoub          #+#    #+#             */
/*   Updated: 2026/03/19 10:44:35 by ahmed            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

#include "push_swap.h"

static int	swap(t_node **top, t_node **bottom, int size)
{
	t_node	*first;
	t_node	*second;

	if (size < 2 || !top || !*top)
		return (0);
	first = *top;
	second = first->next;
	first->next = second->next;
	if (second->next)
		second->next->prev = first;
	second->next = first;
	second->prev = NULL;
	first->prev = second;
	*top = second;
	if (size == 2)
		*bottom = first;
	return (1);
}

void	sa(t_stack *a, t_ops *ops)
{
	if (swap(&a->top, &a->bottom, a->size))
	{
		if (ops)
		{
			ops->sa++;
			ops->total++;
		}
		ft_putstr_fd("sa\n", 1);
	}
}

void	sb(t_stack *b, t_ops *ops)
{
	if (swap(&b->top, &b->bottom, b->size))
	{
		if (ops)
		{
			ops->sb++;
			ops->total++;
		}
		ft_putstr_fd("sb\n", 1);
	}
}

void	ss(t_stack *a, t_stack *b, t_ops *ops)
{
	int	res_a;
	int	res_b;

	res_a = swap(&a->top, &a->bottom, a->size);
	res_b = swap(&b->top, &b->bottom, b->size);
	if (res_a || res_b)
	{
		if (ops)
		{
			ops->ss++;
			ops->total++;
		}
		ft_putstr_fd("ss\n", 1);
	}
}
