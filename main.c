/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: castro <castro@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:34:07 by castro            #+#    #+#             */
/*   Updated: 2026/12/10 11:48:18 by castro           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	msg_error(void)
{
	write(2, "Error\n", 6);
}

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
	//t_stack_node	*node;
	int				start_index;

	state_init(&state);
	if (argc < 2)
		return (0);
	start_index = parse_flags(argv, &state);
	if (start_index == -1)
	{
		msg_error();
		return (1);
	}
	if (ft_parsing(argc, argv, start_index, &state.a) == 1)
	{
		msg_error();
		return (1);
	}
	assign_ranks(&state.a);
	calculate_disorder(&state.a, &state);
	apply_op(&state, PB);
	print_state(&state);
}
