/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive_strategy.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mde-alme <mde-alme@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 09:44:21 by mde-alme          #+#    #+#             */
/*   Updated: 2026/12/20 00:17:42 by mde-alme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	adaptive_strategy(t_state *state)
{
	if (is_sorted(state))
		return ;
	if (state->a.size <= 5)
	{
		sort_small(state);
		return ;
	}
	if (state->disorder < 0.2)
		selection_sort(state);
	else if (state->disorder < 0.5)
		chunk_sort(state);
	else
		lsd_radix_sort(state);
}
