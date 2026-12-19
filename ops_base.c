/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_base.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: castro <castro@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 12:05:57 by mde-alme          #+#    #+#             */
/*   Updated: 2026/12/19 12:49:18 by castro           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	push_op(t_stack_specs *from, t_stack_specs *to)
{
	t_stack_node	*to_push;

	if (!from || !to || from->size == 0)
		return ;
	to_push = pop_top(from);
	add_top(to, to_push);
}

void	rotate_op(t_stack_specs *s)
{
	t_stack_node	*to_rotate;

	if (!s || s->size < 2)
		return ;
	to_rotate = pop_top(s);
	add_bottom(s, to_rotate);
}

void	reverse_op(t_stack_specs *s)
{
	t_stack_node	*to_reverse;

	if (!s || s->size < 2)
		return ;
	to_reverse = pop_bottom(s);
	add_top(s, to_reverse);
}

void	swap_op(t_stack_specs *s)
{
	int	aux;

	if (!s || s->size < 2)
		return ;
	aux = s->top->value;
	s->top->value = s->top->next->value;
	s->top->next->value = aux;
	aux = s->top->rank;
	s->top->rank = s->top->next->rank;
	s->top->next->rank = aux;
}
