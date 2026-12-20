/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_small.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mde-alme <mde-alme@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 22:52:58 by mde-alme          #+#    #+#             */
/*   Updated: 2026/12/20 00:51:43 by mde-alme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	sort_two(t_state *state)
{
	if (state->a.top->rank > state->a.top->next->rank)
		perform_op(state, SA);
}

static void	sort_three(t_state *state)
{
	int	first;
	int	second;
	int	third;

	first = state->a.top->rank;
	second = state->a.top->next->rank;
	third = state->a.top->next->next->rank;
	if (first > second && first > third)
		perform_op(state, RA);
	else if (second > first && second > third)
		perform_op(state, RRA);
	if (state->a.top->rank > state->a.top->next->rank)
		perform_op(state, SA);
}

static void	sort_four_five(t_state *state)
{
	int	rank_pos;

	while (state->a.size > 3 && !is_sorted(state))
	{
		rank_pos = find_rank_pos(&state->a, state->b.size);
		put_rank_a_top(state, rank_pos);
		perform_op(state, PB);
	}
	if (state->a.size == 3)
		sort_three(state);
	while (state->b.size > 0)
		perform_op(state, PA);
}

void	sort_small(t_state *state)
{
	if (state->a.size < 2 || is_sorted(state))
		return ;
	if (state->a.size == 2)
		sort_two(state);
	else if (state->a.size <= 5)
		sort_four_five(state);
}
