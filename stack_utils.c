/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: castro <castro@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 11:36:15 by damuniz           #+#    #+#             */
/*   Updated: 2026/12/06 16:47:45 by castro           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_stack_node	*stack_new_node(int value)
{
	t_stack_node	*node;

	node = malloc(sizeof(*node));
	if (!node)
		return (NULL);
	node->value = value;
	node->rank = 0;
	node->next = node;
	node->previous = node;
	return (node);
}

void	stack_add_front(t_stack_specs *stack, t_stack_node *node)
{
	if (stack->top == NULL)
	{
		stack->top = node;
		stack->bottom = node;
		stack->size = 1;
	}
	else
	{
		node->next = stack->top;
		node->previous = stack->bottom;
		stack->top->previous = node;
		stack->bottom->next = node;
		stack->top = node;
		stack->size += 1;
	}
}
