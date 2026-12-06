/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: damuniz <damuniz@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:34:07 by castro            #+#    #+#             */
/*   Updated: 2026/12/06 14:11:36 by damuniz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static	void	msg_error(void)
{
	write(2, "Error\n", 6);
}

int	main(int argc, char **argv)
{
	t_state	state;
	int		start_index;

	stack_init(&state.a);
	stack_init(&state.b);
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
	
	t_stack_node *node;
	if (state.a.top)
	{
		node = state.a.top;
		do
		{
			printf("%d\n", node->value);
			node = node->next;
		}
		while (node != state.a.top);
	}
}
