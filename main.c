/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahmed <ahmed@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/26 15:48:32 by aalshoub          #+#    #+#             */
/*   Updated: 2026/03/23 11:47:29 by aalshoub         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	init_data(t_data *data, t_stack *a, t_stack *b, t_ops *ops)
{
	a->top = NULL;
	a->bottom = NULL;
	a->size = 0;
	b->top = NULL;
	b->bottom = NULL;
	b->size = 0;
	ft_memset(ops, 0, sizeof(t_ops));
	data->a = a;
	data->b = b;
	data->ops = ops;
	data->error = 0;
	data->benchmark = 0;
	data->disorder = 0.0;
	data->strategy = STRATEGY_ADAPTIVE;
}

static int	parse_input(int argc, char **argv, t_data *data, int **arr)
{
	int	offset;
	int	count;

	offset = 1;
	while (offset < argc && parse_flag(argv[offset], data) > 0)
		offset++;
	if (data->error || argc - offset < 1)
		return (0);
	*arr = parse_number(argc - offset, argv + offset, &count);
	if (!*arr)
		return (0);
	assign_index(*arr, count, data->a);
	return (1);
}

int	main(int argc, char **argv)
{
	t_data	data;
	t_stack	a;
	t_stack	b;
	t_ops	ops;
	int		*arr;

	if (argc < 2)
		return (0);
	init_data(&data, &a, &b, &ops);
	if (!parse_input(argc, argv, &data, &arr))
	{
		if (data.error)
			write(2, "Error\n", 6);
		return (1);
	}
	data.disorder = compute_disorder(data.a);
	adaptive_sort(&data);
	if (data.benchmark)
		print_benchmark(&data);
	free(arr);
	free_all(&data);
	return (0);
}
