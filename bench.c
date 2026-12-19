/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: castro <castro@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 11:59:33 by damuniz           #+#    #+#             */
/*   Updated: 2026/12/19 12:48:13 by castro           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	print_desorder(t_state *stack)
{
	double	desorder;
	int		integer_part;
	int		decimal_part;

	desorder = stack->disorder * 100;
	integer_part = (int)desorder;
	decimal_part = (int)((desorder - integer_part) * 100 + 0.5);
	if (decimal_part == 100)
	{
		integer_part++;
		decimal_part = 0;
	}
	ft_putstr_fd("[bench] disorder: ", 2);
	ft_putnbr_fd(integer_part, 2);
	ft_putchar_fd('.', 2);
	if (decimal_part < 10)
		ft_putchar_fd('0', 2);
	ft_putnbr_fd(decimal_part, 2);
	ft_putstr_fd("%\n", 2);
}

static void	print_adaptive(t_state *stack)
{
	if (stack->used == SIMPLE)
		ft_putstr_fd("[bench] strategy: Adaptive / O(n²)\n", 2);
	else if (stack->used == MEDIUM)
		ft_putstr_fd("[bench] strategy: Adaptive / O(n√n)\n", 2);
	else if (stack->used == COMPLEX)
		ft_putstr_fd("[bench] strategy: Adaptive / O(n log n)\n", 2);
}

static void	print_strategy(t_state *stack)
{
	if (stack->requested == ADAPTIVE)
		print_adaptive(stack);
	else if (stack->used == SIMPLE)
		ft_putstr_fd("[bench] strategy: Simple / O(n²)\n", 2);
	else if (stack->used == MEDIUM)
		ft_putstr_fd("[bench] strategy: Medium / O(n√n)\n", 2);
	else if (stack->used == COMPLEX)
		ft_putstr_fd("[bench] strategy: Complex / O(n log n)\n", 2);
}

static void	print_ops(int *arr)
{
	ft_putstr_fd("[bench] sa: ", 2);
	ft_putnbr_fd(arr[SA], 2);
	ft_putstr_fd(" sb: ", 2);
	ft_putnbr_fd(arr[SB], 2);
	ft_putstr_fd(" ss: ", 2);
	ft_putnbr_fd(arr[SS], 2);
	ft_putstr_fd(" pa: ", 2);
	ft_putnbr_fd(arr[PA], 2);
	ft_putstr_fd(" pb: ", 2);
	ft_putnbr_fd(arr[PB], 2);
	ft_putchar_fd('\n', 2);
	ft_putstr_fd("[bench] ra: ", 2);
	ft_putnbr_fd(arr[RA], 2);
	ft_putstr_fd(" rb: ", 2);
	ft_putnbr_fd(arr[RB], 2);
	ft_putstr_fd(" rr: ", 2);
	ft_putnbr_fd(arr[RR], 2);
	ft_putstr_fd(" rra: ", 2);
	ft_putnbr_fd(arr[RRA], 2);
	ft_putstr_fd(" rrb: ", 2);
	ft_putnbr_fd(arr[RRB], 2);
	ft_putstr_fd(" rrr: ", 2);
	ft_putnbr_fd(arr[RRR], 2);
	ft_putchar_fd('\n', 2);
}

void	bench(t_state *stack)
{
	int			op_count[OP_COUNT];
	int			total_ops;
	t_ops_track	*current;

	ft_bzero(op_count, sizeof(op_count));
	current = stack->top;
	total_ops = 0;
	while (current)
	{
		op_count[current->op]++;
		current = current->next;
		total_ops++;
	}
	print_desorder(stack);
	print_strategy(stack);
	ft_putstr_fd("[bench] total_ops: ", 2);
	ft_putnbr_fd(total_ops, 2);
	ft_putstr_fd("\n", 2);
	print_ops(op_count);
}
