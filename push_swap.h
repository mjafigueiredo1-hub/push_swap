/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mde-alme <mde-alme@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 12:46:02 by castro            #+#    #+#             */
/*   Updated: 2026/12/20 00:58:32 by mde-alme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <unistd.h>
# include <limits.h>
# include <stdlib.h>
# include "libft/libft.h"

typedef struct s_stack_node
{
	int					value;
	int					rank;
	struct s_stack_node	*previous;
	struct s_stack_node	*next;
}	t_stack_node;

typedef struct s_stack_specs
{
	t_stack_node	*top;
	t_stack_node	*bottom;
	int				size;
}	t_stack_specs;

typedef enum e_operation
{
	SA,
	SB,
	SS,
	PA,
	PB,
	RA,
	RB,
	RR,
	RRA,
	RRB,
	RRR,
	OP_COUNT
}	t_operation;

typedef struct s_ops_track
{
	t_operation			op;
	struct s_ops_track	*previous;
	struct s_ops_track	*next;
}	t_ops_track;

typedef enum e_strategy
{
	ADAPTIVE,
	SIMPLE,
	MEDIUM,
	COMPLEX
}	t_strategy;

typedef struct s_state
{
	t_stack_specs	a;
	t_stack_specs	b;
	t_ops_track		*top;
	t_ops_track		*bottom;
	t_strategy		used;
	t_strategy		requested;
	int				is_bench_sel;
	double			disorder;
}	t_state;

int				parse_flags(char **argv, t_state *state);
int				ft_parsing(int argc, char **argv,
					int start_index, t_stack_specs *stack);
void			stack_init(t_stack_specs *stack);
t_stack_node	*stack_new_node(int value);
void			assign_ranks(t_stack_specs *a);
void			push_op(t_stack_specs *from, t_stack_specs *to);
void			rotate_op(t_stack_specs *s);
void			reverse_op(t_stack_specs *s);
void			swap_op(t_stack_specs *s);
t_stack_node	*pop_top(t_stack_specs *s);
t_stack_node	*pop_bottom(t_stack_specs *s);
void			add_top(t_stack_specs *s, t_stack_node *node);
void			add_bottom(t_stack_specs *s, t_stack_node *node);
void			perform_op(t_state *state, t_operation op);
void			apply_op(t_state *state, t_operation op);
int				op_track_add(t_state *state, t_operation op);
void			op_track_flush(t_state *state);
void			op_track_clear(t_state *state);
char			*convert_op_name(t_operation op);
void			state_clear(t_state *state);
void			calculate_disorder(t_stack_specs *stack, t_state *state);
int				parse_input(char *arg, t_stack_specs *stack);
void			bench(t_state *stack);
void			lsd_radix_sort(t_state *state);
void			chunk_sort(t_state *state);
void			selection_sort(t_state *state);
int				find_rank_pos(t_stack_specs *stack, int rank);
void			put_rank_a_top(t_state *state, int rank_pos);
int				is_sorted(t_state *state);
void			sort_small(t_state *state);
void			adaptive_strategy(t_state *state);

#endif
