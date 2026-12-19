/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_strategy.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: castro <castro@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 12:27:30 by mde-alme          #+#    #+#             */
/*   Updated: 2026/12/19 12:07:34 by castro           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	chunck_count(int size)
{
	int	chunks;

	if (size <= 0)
		return (1);
	chunks = 1;
	while ((chunks + 1) * (chunks + 1) <= size)
		chunks++;
	return (chunks);
}

static void	push_chunk_to_b(t_state *state, int min_rank, int max_rank)
{
	int	to_push;

	to_push = max_rank - min_rank + 1;
	while (to_push > 0)
	{
		if (state->a.top->rank <= max_rank)
		{
			perform_op(state, PB);
			to_push--;
		}
		else
			perform_op(state, RA);
	}
}

static void	put_rank_b_top(t_state *state, int rank_pos)
{
	int	i;

	i = 0;
	if (rank_pos <= (state->b.size) / 2)
	{
		while (i < rank_pos)
		{
			perform_op(state, RB);
			i++;
		}
	}
	else
	{
		while (i < state->b.size - rank_pos)
		{
			perform_op(state, RRB);
			i++;
		}
	}
}

static void	push_back_to_a(t_state *state)
{
	int	rank;
	int	rank_pos;

	while (state->b.size > 0)
	{
		rank = state->b.size - 1;
		rank_pos = find_rank_pos(&state->b, rank);
		put_rank_b_top(state, rank_pos);
		perform_op(state, PA);
	}
}

void	chunk_sort(t_state *state)
{
	int	a_size;
	int	chunk_qty;
	int	chunk_size;
	int	chunk_i;
	int	min_rank;
	int	max_rank;

	state->used = MEDIUM;
	if (is_sorted(state))
		return ;
	a_size = state->a.size;
	chunk_qty = chunck_count(a_size);
	chunk_size = (a_size + chunk_qty - 1) / chunk_qty;
	chunk_i = 0;
	while (chunk_i < chunk_qty && chunk_i * chunk_size < a_size)
	{
		min_rank = chunk_i * chunk_size;
		if (min_rank + chunk_size - 1 < a_size - 1)
			max_rank = min_rank + chunk_size - 1;
		else
			max_rank = a_size - 1;
		push_chunk_to_b(state, min_rank, max_rank);
		chunk_i++;
	}
	push_back_to_a(state);
}
