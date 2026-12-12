/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   small_sort.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: patrirod <patrirod@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 18:09:45 by patrirod          #+#    #+#             */
/*   Updated: 2026/12/12 18:11:29 by patrirod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

// Ordena 3 elementos con 3 instrucciones como maximo.
static void	sort_three(t_stack **a, t_config *cfg)
{
	int	x;
	int	y;
	int	z;

	x = (*a)->value;
	y = (*a)->next->value;
	z = (*a)->next->next->value;
	if (x > y && y < z && x < z)
		sa(a, cfg);
	else if (x > y && y > z)
	{
		sa(a, cfg);
		rra(a, cfg);
	}
	else if (x > y && y < z && x > z)
		ra(a, cfg);
	else if (x < y && y > z && x < z)
	{
		sa(a, cfg);
		ra(a, cfg);
	}
	else if (x < y && y > z && x > z)
		rra(a, cfg);
}

// Ordena de 2 a 5 elementos: deja los 3 mayores en a, los ordena
// y devuelve los menores desde b. Maximo 11 instrucciones con 5.
void	sort_small(t_stack **a, t_stack **b, t_config *cfg)
{
	int	size;

	size = stack_size(*a);
	if (size == 2 && (*a)->value > (*a)->next->value)
		sa(a, cfg);
	if (size < 3)
		return ;
	while (stack_size(*a) > 3)
	{
		bring_to_top(a, find_min_pos(*a), cfg);
		pb(a, b, cfg);
	}
	sort_three(a, cfg);
	while (*b)
		pa(a, b, cfg);
}
