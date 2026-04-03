/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahmed <ahmed@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/03 21:42:34 by aalshoub          #+#    #+#             */
/*   Updated: 2026/03/23 11:30:33 by aalshoub         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <limits.h>
# include <stddef.h>
# include <stdlib.h>
# include <unistd.h>

typedef struct s_node
{
	int				data;
	int				index;
	struct s_node	*next;
	struct s_node	*prev;
}					t_node;

typedef struct s_stack
{
	t_node			*top;
	t_node			*bottom;
	int				size;
}					t_stack;

typedef struct s_ops
{
	int				sa;
	int				sb;
	int				ss;
	int				pa;
	int				pb;
	int				ra;
	int				rb;
	int				rr;
	int				rra;
	int				rrb;
	int				rrr;
	int				total;
}					t_ops;

typedef enum e_strategy
{
	STRATEGY_LOW,
	STRATEGY_MEDIUM,
	STRATEGY_HIGH,
	STRATEGY_SIMPLE,
	STRATEGY_COMPLEX,
	STRATEGY_ADAPTIVE
}					t_strategy;

typedef struct s_data
{
	t_stack			*a;
	t_stack			*b;
	t_ops			*ops;
	double			disorder;
	int				benchmark;
	t_strategy		strategy;
	int				error;
	int				is_adaptive;
	int				is_explicit;
}					t_data;

typedef struct s_chunk
{
	int				low;
	int				high;
	int				mid;
	int				pushed;
	int				rotations;
}					t_chunk;

/* ---------- Parsing ---------- */

int		parse_flag(char *arg, t_data *data);
void	ft_putchar_fd(char c, int fd);
void	ft_putstr_fd(char *str, int fd);
size_t	ft_strlen(const char *str);
int		ft_isdigit(int c);
long	ft_atoi(const char *str);
int		ft_strncmp(const char *s1, const char *s2, size_t n);
char	**ft_split(const char *s, char c);
int		*parse_number(int argc, char *argv[], int *out_count);
void	assign_index(int *arr, int size, t_stack *stack_a);
int		get_tokens(int argc, char *argv[], char ***tokens, int *count);
void	free_tokens(char **str);
void	sort_copy(int *arr, int size);
int		get_rank(int *sorted, int size, int val);
int		*make_sorted(int *arr, int size);
t_node	*new_node(int data, int index);
void	append_node(t_stack *stack, t_node *node);
void	*ft_memset(void *s, int c, size_t n);

/* ---------- Operations ---------- */

void	sa(t_stack *a, t_ops *ops);
void	sb(t_stack *b, t_ops *ops);
void	ss(t_stack *a, t_stack *b, t_ops *ops);
void	pa(t_stack *a, t_stack *b, t_ops *ops);
void	pb(t_stack *a, t_stack *b, t_ops *ops);
void	ra(t_stack *a, t_ops *ops);
void	rb(t_stack *b, t_ops *ops);
void	rr(t_stack *a, t_stack *b, t_ops *ops);
void	rra(t_stack *a, t_ops *ops);
void	rrb(t_stack *b, t_ops *ops);
void	rrr(t_stack *a, t_stack *b, t_ops *ops);

/* ---------- Sorting ---------- */

double	compute_disorder(t_stack *a);
void	simple_sort(t_stack *a, t_stack *b, t_ops *ops);
void	chunk_sort(t_stack *a, t_stack *b, t_ops *ops);
void	radix_sort(t_stack *a, t_stack *b, t_ops *ops);
void	adaptive_sort(t_data *data);

/* ---------- Utils ---------- */

void	print_benchmark(t_data *data);
void	free_str_arr(char **arr);
void	free_stack(t_stack *stack);
void	free_all(t_data *data);
int		is_sorted_bench(t_stack *a);

#endif
