/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_revers.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: patrirod <patrirod@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 18:09:57 by patrirod          #+#    #+#             */
/*   Updated: 2026/11/20 18:10:01 by patrirod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	rra(t_stack **a, t_config *cfg)
{
	revers_rotate(a);
	write(1, "rra\n", 4);
	if (cfg)
	{
		cfg->rra_count++;
		cfg->total_ops++;
	}
}

void	rrb(t_stack **b, t_config *cfg)
{
	revers_rotate(b);
	write(1, "rrb\n", 4);
	if (cfg)
	{
		cfg->rrb_count++;
		cfg->total_ops++;
	}
}

void	rrr(t_stack **a, t_stack **b, t_config *cfg)
{
	revers_rotate(a);
	revers_rotate(b);
	write(1, "rrr\n", 4);
	if (cfg)
	{
		cfg->rrr_count++;
		cfg->total_ops++;
	}
}
