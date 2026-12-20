/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_strategy.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mde-alme <mde-alme@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 15:50:59 by mde-alme          #+#    #+#             */
/*   Updated: 2026/12/20 00:52:15 by mde-alme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	max_bits(int size)
{
	int	max_rank;
	int	max_bits;

	if (size <= 1)
		return (0);
	max_rank = size - 1;
	max_bits = 0;
	while ((max_rank >> max_bits) != 0)
		max_bits++;
	return (max_bits);
}

static void	bit_i_pass(t_state *state, int bit_i)
{
	int	a_size;
	int	node_j;

	a_size = state->a.size;
	node_j = 0;
	while (node_j < a_size)
	{
		if (((state->a.top->rank >> bit_i) & 1) == 0)
			perform_op(state, PB);
		else
			perform_op(state, RA);
		node_j++;
	}
	while (state->b.size != 0)
		perform_op(state, PA);
}

void	lsd_radix_sort(t_state *state)
{
	int	max_rank_bits;
	int	bit_i;

	if (!state)
		return ;
	state->used = COMPLEX;
	max_rank_bits = max_bits(state->a.size);
	bit_i = 0;
	while (bit_i < max_rank_bits)
	{
		if (is_sorted(state))
			return ;
		bit_i_pass(state, bit_i);
		bit_i++;
	}
}
