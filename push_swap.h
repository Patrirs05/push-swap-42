/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: patrirod <patrirod@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 18:09:07 by patrirod          #+#    #+#             */
/*   Updated: 2026/12/12 18:54:31 by patrirod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include "libft/libft.h"
# include <unistd.h>
# include <stdlib.h>
# include <stddef.h>

typedef struct s_node
{
	int				value;
	int				index;
	struct s_node	*next;
	struct s_node	*prev;
}	t_stack;

typedef struct s_config
{
	int			strategy;
	int			bench;
	int			error;
	double		disorder;
	int			total_ops;
	int			ra_count;
	int			rb_count;
	int			rr_count;
	int			rra_count;
	int			rrb_count;
	int			rrr_count;
	int			pa_count;
	int			pb_count;
	int			sa_count;
	int			sb_count;
	int			ss_count;
}	t_config;

//parse(correcciòn de errores)
int				is_valid_number(char *str);
long long		ft_atoi_safe(char *str, int *error);
int				duplicate(t_stack *stack, int n);
int				add_number(t_stack **stack, char *str);
void			free_split(char **split);
//a y b
t_stack			*parse_args(int argc, char **argv, t_config *cfg);
//stack
t_stack			*ft_new_node(int n);
void			add_back(t_stack **stack, t_stack *new);
void			free_stack(t_stack **stack);
////utils_base (swap, push, rotate, revers_rotate)
void			swap(t_stack **stack);
void			push(t_stack **from, t_stack **to);
void			rotate(t_stack **stack);
void			revers_rotate(t_stack **stack);
//utils_s_p
void			sa(t_stack **a, t_config *cfg);
void			sb(t_stack **b, t_config *cfg);
void			ss(t_stack **a, t_stack **b, t_config *cfg);
void			pa(t_stack **a, t_stack **b, t_config *cfg);
void			pb(t_stack **a, t_stack **b, t_config *cfg);
//utils_rotate
void			ra(t_stack **a, t_config *cfg);
void			rb(t_stack **b, t_config *cfg);
void			rr(t_stack **a, t_stack **b, t_config *cfg);
//utils_revers
void			rra(t_stack **a, t_config *cfg);
void			rrb(t_stack **b, t_config *cfg);
void			rrr(t_stack **a, t_stack **b, t_config *cfg);
//flags
int				ft_strcmp(char *s1, char *s2);
int				is_strategy_flag(char *str, t_config *cfg);
int				is_flag(char *str, t_config *cfg);
//base_alg
int				stack_size(t_stack *stack);
int				find_min_pos(t_stack *stack);
//simple_alg
void			bring_to_top(t_stack **a, int pos, t_config *cfg);
void			selection_sort(t_stack **a, t_stack **b, t_config *cfg);
//medium_alg
void			bubble_sort_array(int *arr, int size);
void			index_stack_a(t_stack *stack_a, int size);
int				get_chunk_size(int size);
void			push_all_chunks(t_stack **stack_a, t_stack **stack_b,
					t_config *cfg);
int				find_max_index_position(t_stack *stack_b);
void			bring_max_to_top(t_stack **stack_b, int max_pos,
					t_config *cfg);
void			return_to_a(t_stack **stack_a, t_stack **stack_b,
					t_config *cfg);
void			sort_with_chunks(t_stack **stack_a, t_stack **stack_b,
					t_config *cfg);
//complex_alg
int				get_max_bits(t_stack *stack);
void			radix_sort_pass(t_stack **stack_a,
					t_stack **stack_b, int bit, t_config *cfg);
void			sort_radix(t_stack **stack_a, t_stack **stack_b,
					t_config *cfg);
//small_alg
void			sort_small(t_stack **a, t_stack **b, t_config *cfg);
//adaptive_alg
double			compute_disorder(t_stack *a);
void			adaptive_sort(t_stack **stack_a, t_stack **stack_b,
					t_config *cfg);
//bench
void			print_bench(t_config *cfg);
void			init_config(t_config *cfg);

#endif