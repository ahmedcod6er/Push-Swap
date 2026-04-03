/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   index_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aalshoub <aalshoub@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/02 00:19:04 by aalshoub          #+#    #+#             */
/*   Updated: 2026/03/02 00:19:54 by aalshoub         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_copy(int *arr, int size)
{
	int	temp;
	int	i;
	int	j;

	i = 0;
	while (i < size - 1)
	{
		j = 0;
		while (j < size - i - 1)
		{
			if (arr[j] > arr[j + 1])
			{
				temp = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = temp;
			}
			j++;
		}
		i++;
	}
}

int	get_rank(int *sorted, int size, int val)
{
	int	i;

	i = 0;
	while (i < size)
	{
		if (sorted[i] == val)
			return (i);
		i++;
	}
	return (-1);
}

int	*make_sorted(int *arr, int size)
{
	int	*sorted;
	int	i;

	sorted = (int *)malloc(sizeof(int) * size);
	if (!sorted)
		return (NULL);
	i = 0;
	while (i < size)
	{
		sorted[i] = arr[i];
		i++;
	}
	sort_copy(sorted, size);
	return (sorted);
}
