/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: damuniz <damuniz@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:34:07 by castro            #+#    #+#             */
/*   Updated: 2026/12/13 11:44:31 by damuniz          ###   ########.fr       */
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

int	main(int argc, char **argv)
{
	t_state			state;
	int				start_index;

	state_init(&state);
	if (argc < 2)
		return (0);
	start_index = parse_flags(argv, &state);
	if (start_index == -1)
	{
		return (1);
	}
	if (ft_parsing(argc, argv, start_index, &state.a) == 1)
	{
		state_clear(&state);
		return (1);
	}
	assign_ranks(&state.a);
	calculate_disorder(&state.a, &state);
	//apply_op(&state, PB);
	lsd_radix_sort(&state);
	op_track_flush(&state);
	state_clear(&state);
	//print_state(&state);
	return (0);
}
