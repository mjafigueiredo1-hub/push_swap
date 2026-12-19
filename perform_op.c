/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   perform_op.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: castro <castro@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 18:19:33 by mde-alme          #+#    #+#             */
/*   Updated: 2026/12/19 12:45:30 by castro           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	state_clear(t_state *state)
{
	t_stack_node	*next;

	if (!state)
		return ;
	while (state->a.size > 0)
	{
		next = state->a.top->next;
		free(state->a.top);
		state->a.top = next;
		state->a.size--;
	}
	state->a.top = NULL;
	state->a.bottom = NULL;
	while (state->b.size > 0)
	{
		next = state->b.top->next;
		free(state->b.top);
		state->b.top = next;
		state->b.size--;
	}
	state->b.top = NULL;
	state->b.bottom = NULL;
	op_track_clear(state);
}

void	perform_op(t_state *state, t_operation op)
{
	int	op_added;

	if (!state)
		return ;
	apply_op(state, op);
	op_added = op_track_add(state, op);
	if (!op_added)
	{
		state_clear(state);
		write(2, "Error\n", 6);
		exit(1);
	}
}
