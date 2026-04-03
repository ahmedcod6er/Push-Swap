/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_number.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahmed <ahmed@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/03 21:43:20 by aalshoub          #+#    #+#             */
/*   Updated: 2026/03/23 11:52:13 by aalshoub         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	valid_input(const char *str)
{
	int	i;

	i = 0;
	if (!str || str[0] == '\0')
		return (0);
	if (str[i] == '+' || str[i] == '-')
		i++;
	if (str[i] == '\0')
		return (0);
	while (str[i])
	{
		if (!(str[i] >= '0' && str[i] <= '9'))
			return (0);
		i++;
	}
	return (1);
}

static int	fill_array(char **tkns, int *arr, int count)
{
	long	val;
	int		i;

	i = 0;
	while (i < count)
	{
		if (!valid_input(tkns[i]))
			return (0);
		val = ft_atoi(tkns[i]);
		if (val > 2147483647 || val < -2147483648)
			return (0);
		arr[i] = (int)val;
		i++;
	}
	return (1);
}

static int	duplicates(int *arr, int size)
{
	int	i;
	int	j;

	i = 0;
	while (i < size)
	{
		j = i + 1;
		while (j < size)
		{
			if (arr[i] == arr[j])
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}

static int	*alloc_and_fill(char **tkns, int cnt)
{
	int	*arr;

	arr = malloc(cnt * sizeof(int));
	if (!arr)
		return (NULL);
	if (!fill_array(tkns, arr, cnt) || duplicates(arr, cnt))
	{
		free(arr);
		write(2, "Error\n", 6);
		return (NULL);
	}
	return (arr);
}

int	*parse_number(int argc, char *argv[], int *out_count)
{
	char	**tkns;
	int		*arr;
	int		cnt;
	int		split;

	split = get_tokens(argc, argv, &tkns, &cnt);
	if (split == 0 || cnt == 0)
	{
		write(2, "Error\n", 6);
		return (NULL);
	}
	arr = alloc_and_fill(tkns, cnt);
	if (split == 1)
		free_tokens(tkns);
	if (!arr)
		return (NULL);
	*out_count = cnt;
	return (arr);
}
