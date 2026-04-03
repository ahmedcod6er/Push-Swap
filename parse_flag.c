/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_flag.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahmed <ahmed@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/03 21:43:43 by aalshoub          #+#    #+#             */
/*   Updated: 2026/03/19 01:13:30 by ahmed            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	is_flag(char *arg)
{
	if (arg[0] == '-' && arg[1] == '-' && arg[2])
		return (1);
	return (0);
}

static int	match_flag(char *arg, char *flag)
{
	size_t	i;

	i = 0;
	while (flag[i])
	{
		if (arg[i] != flag[i])
			return (0);
		i++;
	}
	if (arg[i] != '\0')
		return (0);
	return (1);
}

static void	apply_flag(char *arg, t_data *data)
{
	if (match_flag(arg, "--simple"))
		data->strategy = STRATEGY_SIMPLE;
	else if (match_flag(arg, "--medium"))
		data->strategy = STRATEGY_MEDIUM;
	else if (match_flag(arg, "--complex"))
		data->strategy = STRATEGY_COMPLEX;
	else if (match_flag(arg, "--adaptive"))
		data->strategy = STRATEGY_ADAPTIVE;
	else if (match_flag(arg, "--bench"))
		data->benchmark = 1;
	else
	{
		ft_putstr_fd("Error\n", 2);
		data->error = 1;
	}
}

int	parse_flag(char *arg, t_data *data)
{
	if (!is_flag(arg))
		return (0);
	apply_flag(arg, data);
	if (data->error)
		return (-1);
	return (1);
}
