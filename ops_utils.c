/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: castro <castro@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 19:45:52 by mde-alme          #+#    #+#             */
/*   Updated: 2026/12/10 18:58:30 by mde-alme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	apply_op(t_state *state, t_operation op)
{
	if (op == SA || op == SS)
		swap_op(&state->a);
	if (op == SB || op == SS)
		swap_op(&state->b);
	if (op == PA)
		push_op(&state->b, &state->a);
	if (op == PB)
		push_op(&state->a, &state->b);
	if (op == RA || op == RR)
		rotate_op(&state->a);
	if (op == RB || op == RR)
		rotate_op(&state->b);
	if (op == RRA || op == RRR)
		reverse_op(&state->a);
	if (op == RRB || op == RRR)
		reverse_op(&state->b);
}

int	op_track_add(t_state *state, t_operation op)
{
	t_ops_track	*op_node;

	if (!state)
		return (0);
	op_node = malloc(sizeof(*op_node));
	if (!op_node)
		return (0);
	op_node->op = op;
	op_node->next = NULL;
	op_node->previous = state->bottom;
	if (state->bottom)
		state->bottom->next = op_node;
	else
		state->top = op_node;
	state->bottom = op_node;
	return (1);
}

void	op_track_flush(t_state *state)
{
	t_ops_track	*current;

	if (!state)
		return ;
	current = state->top;
	while (current)
	{
		ft_putendl_fd(convert_op_name(current->op), 1);
		current = current->next;
	}
}

void	op_track_clear(t_state *state)
{
	t_ops_track	*next;

	if (!state)
		return ;
	while (state->top)
	{
		next = state->top->next;
		free(state->top);
		state->top = next;
	}
	state->bottom = NULL;
}

char	*convert_op_name(t_operation op)
{
	if (op == SA)
		return ("sa");
	else if (op == SB)
		return ("sb");
	else if (op == SS)
		return ("ss");
	else if (op == PA)
		return ("pa");
	else if (op == PB)
		return ("pb");
	else if (op == RA)
		return ("ra");
	else if (op == RB)
		return ("rb");
	else if (op == RR)
		return ("rr");
	else if (op == RRA)
		return ("rra");
	else if (op == RRB)
		return ("rrb");
	else if (op == RRR)
		return ("rrr");
	return ("");
}
