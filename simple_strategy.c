/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_strategy.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mde-alme <mde-alme@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 23:39:59 by mde-alme          #+#    #+#             */
/*   Updated: 2026/12/19 23:28:08 by mde-alme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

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
