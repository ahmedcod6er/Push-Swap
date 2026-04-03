/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   benchmark.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahmed <ahmed@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/26 15:37:57 by aalshoub          #+#    #+#             */
/*   Updated: 2026/03/19 01:03:37 by ahmed            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "push_swap.h"

void	print_int_fd(int n, int fd)
{
	if (n < 0)
	{
		ft_putchar_fd('-', fd);
		n = -n;
	}
	if (n >= 10)
		print_int_fd(n / 10, fd);
	ft_putchar_fd((n % 10) + '0', fd);
}

static void	print_strategy_name(t_data *data)
{
	if (data->strategy == STRATEGY_SIMPLE)
		ft_putstr_fd("Simple / O(n^2)\n", 2);
	else if (data->strategy == STRATEGY_MEDIUM)
	{
		if (data->is_explicit)
			ft_putstr_fd("Medium / O(n*sqrt(n))\n", 2);
		else
			ft_putstr_fd("Adaptive / O(n*sqrt(n))\n", 2);
	}
	else if (data->strategy == STRATEGY_COMPLEX
		|| data->strategy == STRATEGY_HIGH)
	{
		if (data->is_explicit)
			ft_putstr_fd("Complex / O(n log n)\n", 2);
		else
			ft_putstr_fd("Adaptive / O(n log n)\n", 2);
	}
	else if (data->strategy == STRATEGY_LOW)
		ft_putstr_fd("Adaptive / O(n)\n", 2);
	else
		ft_putstr_fd("Adaptive\n", 2);
}

static void	print_ops_details(t_ops *ops)
{
	ft_putstr_fd("\n[bench] ra: ", 2);
	print_int_fd(ops->ra, 2);
	ft_putstr_fd(" rb: ", 2);
	print_int_fd(ops->rb, 2);
	ft_putstr_fd(" rr: ", 2);
	print_int_fd(ops->rr, 2);
	ft_putstr_fd(" rra: ", 2);
	print_int_fd(ops->rra, 2);
	ft_putstr_fd(" rrb: ", 2);
	print_int_fd(ops->rrb, 2);
	ft_putstr_fd(" rrr: ", 2);
	print_int_fd(ops->rrr, 2);
	ft_putchar_fd('\n', 2);
}

static void	print_ops(t_ops *ops)
{
	ft_putstr_fd("[bench] total_ops: ", 2);
	print_int_fd(ops->total, 2);
	ft_putstr_fd("\n[bench] sa: ", 2);
	print_int_fd(ops->sa, 2);
	ft_putstr_fd(" sb: ", 2);
	print_int_fd(ops->sb, 2);
	ft_putstr_fd(" ss: ", 2);
	print_int_fd(ops->ss, 2);
	ft_putstr_fd(" pa: ", 2);
	print_int_fd(ops->pa, 2);
	ft_putstr_fd(" pb: ", 2);
	print_int_fd(ops->pb, 2);
	print_ops_details(ops);
}

void	print_benchmark(t_data *data)
{
	int	whole;
	int	frac;

	if (data->benchmark != 1)
		return ;
	whole = (int)(data->disorder * 100);
	frac = (int)(data->disorder * 10000) % 100;
	ft_putstr_fd("[bench] disorder: ", 2);
	print_int_fd(whole, 2);
	ft_putchar_fd('.', 2);
	if (frac < 10)
		ft_putchar_fd('0', 2);
	print_int_fd(frac, 2);
	ft_putstr_fd("%\n[bench] strategy: ", 2);
	print_strategy_name(data);
	print_ops(data->ops);
	ft_putstr_fd("[bench] sorted: ", 2);
	if (is_sorted_bench(data->a))
		ft_putstr_fd("OK\n", 2);
	else
		ft_putstr_fd("FAIL\n", 2);
}
