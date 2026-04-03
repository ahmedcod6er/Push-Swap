/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aalshoub <aalshoub@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/03 21:42:48 by aalshoub          #+#    #+#             */
/*   Updated: 2026/03/03 21:42:49 by aalshoub         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	push(t_stack *src, t_stack *dst)
{
	t_node	*node;

	if (!src || !src->top)
		return ;
	node = src->top;
	src->top = node->next;
	if (src->top)
		src->top->prev = NULL;
	else
		src->bottom = NULL;
	src->size--;
	node->prev = NULL;
	node->next = dst->top;
	if (dst->top)
		dst->top->prev = node;
	else
		dst->bottom = node;
	dst->top = node;
	dst->size++;
}

void	pa(t_stack *a, t_stack *b, t_ops *ops)
{
	if (!b || !b->top)
		return ;
	push(b, a);
	ops->pa++;
	ops->total++;
	ft_putstr_fd("pa\n", 1);
}

void	pb(t_stack *a, t_stack *b, t_ops *ops)
{
	if (!a || !a->top)
		return ;
	push(a, b);
	ops->pb++;
	ops->total++;
	ft_putstr_fd("pb\n", 1);
}
