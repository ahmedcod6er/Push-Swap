/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aalshoub <aalshoub@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/03 21:43:03 by aalshoub          #+#    #+#             */
/*   Updated: 2026/03/03 21:43:04 by aalshoub         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	get_tokens(int argc, char *argv[], char ***tokens, int *count)
{
	int	i;

	if (argc == 1)
	{
		if (argv[0][0] == '\0')
			return (0);
		*tokens = ft_split(argv[0], ' ');
		if (!(*tokens) || !(*tokens)[0])
		{
			if (*tokens)
				free(*tokens);
			return (0);
		}
		i = 0;
		while ((*tokens)[i])
			i++;
		*count = i;
		return (1);
	}
	*tokens = argv;
	*count = argc;
	return (2);
}

void	free_tokens(char **str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		free(str[i]);
		i++;
	}
	free(str);
}
