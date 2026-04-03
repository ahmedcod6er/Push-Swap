/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahmed <ahmed@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/03 21:41:50 by aalshoub          #+#    #+#             */
/*   Updated: 2026/03/19 10:41:40 by ahmed            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	rotate(t_stack *stack)
{
	t_node	*first;
	t_node	*last;

	if (!stack || stack->size < 2)
		return ;
	first = stack->top;
	last = stack->bottom;
	stack->top = first->next;
	stack->top->prev = NULL;
	first->next = NULL;
	first->prev = last;
	last->next = first;
	stack->bottom = first;
}

void	ra(t_stack *a, t_ops *ops)
{
	if (!a || !ops)
		return ;
	rotate(a);
	ops->ra++;
	ops->total++;
	ft_putstr_fd("ra\n", 1);
}

void	rb(t_stack *b, t_ops *ops)
{
	if (!b || !ops)
		return ;
	rotate(b);
	ops->rb++;
	ops->total++;
	ft_putstr_fd("rb\n", 1);
}

void	rr(t_stack *a, t_stack *b, t_ops *ops)
{
	if (!a || !b || !ops)
		return ;
	rotate(a);
	rotate(b);
	ops->rr++;
	ops->total++;
	ft_putstr_fd("rr\n", 1);
}
