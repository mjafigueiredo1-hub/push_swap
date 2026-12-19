/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mde-alme <mde-alme@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 16:51:31 by mde-alme          #+#    #+#             */
/*   Updated: 2026/12/19 01:37:31 by mde-alme         ###   ########.fr       */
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
	int					value; /*value given in command line*/
	int					rank; /*position of value in the sorted list*/
	struct s_stack_node	*previous; /*node above, towards top of stack*/
	struct s_stack_node	*next; /*node bellow, towards bottom of stack*/
}	t_stack_node;

typedef struct s_stack_specs
{
	t_stack_node	*top; /*first node of a stack*/
	t_stack_node	*bottom; /*last node of a stack*/
	int				size; /*nr of nodes of a stack*/
}	t_stack_specs;

typedef enum e_operation /*OP_count is automatically the nr of ops*/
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

/*operation sequence can be recorded. Op optimization can be done
by canceling op pairs that can be combined into 1*/
typedef struct s_ops_track
{
	t_operation			op;
	struct s_ops_track	*previous; /*previous operation*/
	struct s_ops_track	*next; /*next operation*/
}	t_ops_track;

typedef enum e_strategy /*identifies a sorting strategy*/
{
	ADAPTIVE,
	SIMPLE,
	MEDIUM,
	COMPLEX
}	t_strategy;

typedef struct s_state
{
	t_stack_specs	a; /*current specs of stack a*/
	t_stack_specs	b; /*current specs of stack b*/
	t_ops_track		*top; /*first operatio = first node of
	the performed operations linked list*/
	t_ops_track		*bottom; /*last operation = last node
	of the performed operations linked list*/
	t_strategy		used; /*strategy actually used for sorting*/
	t_strategy		requested; /*strategy requested by user*/
	int				is_bench_sel; /* 1 if --bench is given, 0 otherwise*/
	double			disorder; /*computed before stacks are changed*/
}	t_state;

int				parse_flags(char **argv, t_state *state);
int				ft_parsing(int argc, char **argv,
					int start_index, t_stack_specs *stack);
void			stack_init(t_stack_specs *stack);
t_stack_node	*stack_new_node(int value);
void 			assign_ranks(t_stack_specs *a);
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
int				is_sorted(t_state *state);
int				max_bits(int size);
void			bit_i_pass(t_state *state, int bit_i);
void			lsd_radix_sort(t_state *state);
void			stack_clear(t_stack_specs *stack);
int	            find_rank_pos(t_stack_specs stack, int rank);
int	            chunck_count(int size);
void	        push_chunk_to_b(t_state *state, int min_rank, int max_rank);
void	        put_rank_b_top(t_state *state, int rank_pos);
void	        push_back_to_a(t_state *state);
void	        chunk_sort(t_state *state);
void	        put_rank_a_top(t_state *state, int rank_pos);
void	        selection_sort(t_state *state);

// Funções para imprimir testes
void	print_state(t_state *state);
#endif
