/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rotate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahmed <ahmed@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/03 21:42:07 by aalshoub          #+#    #+#             */
/*   Updated: 2026/03/19 10:40:31 by ahmed            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	reverse_rotate(t_stack *stack)
{
	t_node	*first;
	t_node	*last;

	if (!stack || stack->size < 2)
		return ;
	first = stack->top;
	last = stack->bottom;
	stack->bottom = last->prev;
	stack->bottom->next = NULL;
	last->prev = NULL;
	last->next = first;
	first->prev = last;
	stack->top = last;
}

void	rra(t_stack *a, t_ops *ops)
{
	if (!a || !ops)
		return ;
	reverse_rotate(a);
	ops->rra++;
	ops->total++;
	ft_putstr_fd("rra\n", 1);
}

void	rrb(t_stack *b, t_ops *ops)
{
	if (!b || !ops)
		return ;
	reverse_rotate(b);
	ops->rrb++;
	ops->total++;
	ft_putstr_fd("rrb\n", 1);
}

void	rrr(t_stack *a, t_stack *b, t_ops *ops)
{
	if (!a || !b || !ops)
		return ;
	reverse_rotate(a);
	reverse_rotate(b);
	ops->rrr++;
	ops->total++;
	ft_putstr_fd("rrr\n", 1);
}
