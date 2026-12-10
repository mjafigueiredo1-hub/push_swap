/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_print.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: castro <castro@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 11:34:09 by castro            #+#    #+#             */
/*   Updated: 2026/12/10 11:51:45 by castro           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	print_stack(t_stack_specs *stack)
{
	t_stack_node	*current;

	if (!stack || !stack->top)
	{
		ft_putchar_fd('\n', 1);
		return ;
	}
	current = stack->top;
	while (current)
	{
		ft_putnbr_fd(current->value, 1);
		ft_putchar_fd(' ', 1);
		current = current->next;
		if (current == stack->top)
			break ;
	}
	ft_putchar_fd('\n', 1);
}

static void	print_rank(t_stack_specs *stack)
{
	t_stack_node	*current;

	if (!stack || !stack->top)
	{
		ft_putchar_fd('\n', 1);
		return ;
	}
	current = stack->top;
	while (current)
	{
		ft_putnbr_fd(current->rank, 1);
		ft_putchar_fd(' ', 1);
		current = current->next;
		if (current == stack->top)
			break ;
	}
	ft_putchar_fd('\n', 1);
}

void	print_state(t_state *state)
{
	if (!state)
		return ;
	ft_putstr_fd("STACK A: ", 1);
	print_stack(&state->a);
	ft_putstr_fd("RANK: ", 1);
	print_rank(&state->a);
	ft_putstr_fd("STACK B: ", 1);
	print_stack(&state->b);
	ft_putstr_fd("RANK: ", 1);
	print_rank(&state->b);
}
