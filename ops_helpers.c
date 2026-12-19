/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_helpers.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: castro <castro@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 12:05:07 by mde-alme          #+#    #+#             */
/*   Updated: 2026/12/19 12:45:38 by castro           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_stack_node	*pop_top(t_stack_specs *s)
{
	t_stack_node	*top;

	if (!s || s->size == 0)
		return (NULL);
	top = s->top;
	if (s->size == 1)
	{
		s->top = NULL;
		s->bottom = NULL;
	}
	else
	{
		s->top = top->next;
		s->top->previous = s->bottom;
		s->bottom->next = s->top;
	}
	top->next = NULL;
	top->previous = NULL;
	s->size--;
	return (top);
}

t_stack_node	*pop_bottom(t_stack_specs *s)
{
	t_stack_node	*bottom;

	if (!s || s->size == 0)
		return (NULL);
	bottom = s->bottom;
	if (s->size == 1)
	{
		s->top = NULL;
		s->bottom = NULL;
	}
	else
	{
		s->bottom = bottom->previous;
		s->bottom->next = s->top;
		s->top->previous = s->bottom;
	}
	bottom->next = NULL;
	bottom->previous = NULL;
	s->size--;
	return (bottom);
}

void	add_top(t_stack_specs *s, t_stack_node *node)
{
	if (!s || !node)
		return ;
	if (s->size == 0)
	{
		node->next = node;
		node->previous = node;
		s->top = node;
		s->bottom = node;
	}
	else
	{
		node->next = s->top;
		node->previous = s->bottom;
		s->top->previous = node;
		s->bottom->next = node;
		s->top = node;
	}
	s->size++;
}

void	add_bottom(t_stack_specs *s, t_stack_node *node)
{
	if (!s || !node)
		return ;
	if (s->size == 0)
	{
		node->next = node;
		node->previous = node;
		s->top = node;
		s->bottom = node;
	}
	else
	{
		node->previous = s->bottom;
		node->next = s->top;
		s->bottom->next = node;
		s->top->previous = node;
		s->bottom = node;
	}
	s->size++;
}
