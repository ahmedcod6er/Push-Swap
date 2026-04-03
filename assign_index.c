/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   assign_index.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aalshoub <aalshoub@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/26 15:37:18 by aalshoub          #+#    #+#             */
/*   Updated: 2026/03/02 00:23:49 by aalshoub         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	assign_index(int *arr, int size, t_stack *stack_a)
{
	int		*sorted;
	t_node	*node;
	int		i;

	sorted = make_sorted(arr, size);
	if (!sorted)
	{
		ft_putstr_fd("Error\n", 2);
		return ;
	}
	i = 0;
	while (i < size)
	{
		node = new_node(arr[i], get_rank(sorted, size, arr[i]));
		if (!node)
		{
			free(sorted);
			ft_putstr_fd("Error\n", 2);
			return ;
		}
		append_node(stack_a, node);
		i++;
	}
	free(sorted);
}
