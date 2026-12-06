/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   assign_ranks.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mde-alme <mde-alme@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 11:42:33 by mde-alme          #+#    #+#             */
/*   Updated: 2026/12/06 14:19:13 by mde-alme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*This logic assigns ranks from 0 to size-1*/
void assign_ranks(t_stack_specs *a)
{
    int i;
    int j;
    int count;
    t_stack_node *to_rank;
    t_stack_node *to_comp;

    i = 0;
    to_rank = a->top;
    while (i < a->size)
    {
        j = 0;
        count = 0;
        to_comp = a->top;
        while (j < a->size)
        {
            if (to_rank->value > to_comp->value)
                count++;
            to_comp = to_comp->next;
            j++;
        }
        to_rank->rank = count;
        to_rank = to_rank->next;
        i++;
    }

}


