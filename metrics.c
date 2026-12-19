/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   metrics.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: castro <castro@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 16:53:49 by castro            #+#    #+#             */
/*   Updated: 2026/12/19 12:48:50 by castro           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	count_desordered_pairs(t_stack_specs *stack)
{
	t_stack_node	*current;
	t_stack_node	*compare;
	int				desordered_pairs;

	current = stack->top;
	desordered_pairs = 0;
	while (current != stack->bottom)
	{
		compare = current->next;
		while (compare != stack->top)
		{
			if (current->value > compare->value)
				desordered_pairs++;
			compare = compare->next;
		}
		current = current->next;
	}
	return (desordered_pairs);
}

void	calculate_disorder(t_stack_specs *stack, t_state *state)
{
	int	total_pairs;
	int	desordered_pairs;

	if (stack->size < 2)
	{
		state->disorder = 0.0;
		return ;
	}
	total_pairs = ((stack->size * (stack->size - 1)) / 2);
	desordered_pairs = count_desordered_pairs(stack);
	state->disorder = ((double)desordered_pairs / total_pairs);
}
