/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   strategies_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mde-alme <mde-alme@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 23:17:45 by mde-alme          #+#    #+#             */
/*   Updated: 2026/12/19 23:28:03 by mde-alme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	is_sorted(t_state *state)
{
	int				i;
	t_stack_node	*current;

	if (!state)
		return (0);
	i = 0;
	current = state->a.top;
	while (i < state->a.size - 1)
	{
		if (current->next->rank != current->rank + 1)
			return (0);
		current = current->next;
		i++;
	}
	return (1);
}

int	find_rank_pos(t_stack_specs *stack, int rank)
{
	t_stack_node	*node;
	int				node_idx;

	node = stack->top;
	node_idx = 0;
	while (node_idx < stack->size)
	{
		if (node->rank == rank)
			return (node_idx);
		node = node->next;
		node_idx++;
	}
	return (-1);
}
void	put_rank_a_top(t_state *state, int rank_pos)
{
	int	i;

	i = 0;
	if (rank_pos <= (state->a.size) / 2)
	{
		while (i < rank_pos)
		{
			perform_op(state, RA);
			i++;
		}
	}
	else
	{
		while (i < state->a.size - rank_pos)
		{
			perform_op(state, RRA);
			i++;
		}
	}
}
