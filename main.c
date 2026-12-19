/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: castro <castro@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:34:07 by castro            #+#    #+#             */
/*   Updated: 2026/12/19 12:43:01 by castro           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	state_init(t_state	*state)
{
	stack_init(&state->a);
	stack_init(&state->b);
	state->bottom = NULL;
	state->top = NULL;
}

static int	error_exit(t_state *state)
{
	ft_putstr_fd("Error\n", 2);
	state_clear(state);
	return (1);
}

static void	execute_strategy(t_state *state)
{
	if (state->requested == SIMPLE)
		selection_sort(state);
	else if (state->requested == MEDIUM)
		chunk_sort(state);
	else if (state->requested == COMPLEX)
		lsd_radix_sort(state);
	else if (state->requested == ADAPTIVE)
		adaptive_strategy(state);
}

int	main(int argc, char **argv)
{
	t_state			state;
	int				start_index;

	state_init(&state);
	if (argc < 2)
		return (0);
	start_index = parse_flags(argv, &state);
	if (start_index == -1)
		return (error_exit(&state));
	if (ft_parsing(argc, argv, start_index, &state.a) == 1)
		return (error_exit(&state));
	assign_ranks(&state.a);
	calculate_disorder(&state.a, &state);
	execute_strategy(&state);
	if (state.is_bench_sel == 0)
		op_track_flush(&state);
	else
		bench(&state);
	state_clear(&state);
	return (0);
}
