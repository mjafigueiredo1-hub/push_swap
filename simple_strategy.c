/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_strategy.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: castro <castro@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 23:39:59 by mde-alme          #+#    #+#             */
/*   Updated: 2026/12/19 12:06:49 by castro           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	put_rank_a_top(t_state *state, int rank_pos)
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

void	selection_sort(t_state *state)
{
	int	rank;
	int	rank_pos;

	state->used = SIMPLE;
	while (!is_sorted(state))
	{
		rank = state->b.size;
		rank_pos = find_rank_pos(&state->a, rank);
		put_rank_a_top(state, rank_pos);
		perform_op(state, PB);
	}
	while (state->b.size > 0)
		perform_op(state, PA);
}
