/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_parsing.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: castro <castro@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:34:09 by castro            #+#    #+#             */
/*   Updated: 2026/12/19 12:49:38 by castro           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	has_duplicate(t_stack_specs *stack)
{
	t_stack_node	*current;
	t_stack_node	*compare;

	if (!stack || !stack->top)
		return (1);
	current = stack->top;
	while (current != stack->bottom)
	{
		compare = current->next;
		while (compare != stack->bottom->next)
		{
			if (compare->value == current->value)
				return (1);
			compare = compare->next;
		}
		current = current->next;
	}
	return (0);
}

int	ft_parsing(int argc, char **argv, int start_index, t_stack_specs *stack)
{
	int	i;

	i = start_index;
	while (i < argc)
	{
		if (parse_input(argv[i], stack))
			return (1);
		i++;
	}
	return (has_duplicate(stack));
}
