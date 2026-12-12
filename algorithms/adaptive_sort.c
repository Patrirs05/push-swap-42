/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive_sort.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: patrirod <patrirod@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 10:19:28 by marvin            #+#    #+#             */
/*   Updated: 2026/12/12 18:52:50 by patrirod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	adaptive_sort(t_stack **stack_a, t_stack **stack_b, t_config *cfg)
{
	double	disorder;

	if (stack_size(*stack_a) <= 5)
		return (sort_small(stack_a, stack_b, cfg));
	disorder = compute_disorder(*stack_a);
	if (disorder == 0.0)
		return ;
	else if (disorder < 0.2)
		selection_sort(stack_a, stack_b, cfg);
	else if (disorder < 0.5)
		sort_with_chunks(stack_a, stack_b, cfg);
	else
		sort_radix(stack_a, stack_b, cfg);
}
