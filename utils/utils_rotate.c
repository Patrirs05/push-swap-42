/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_rotate.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: patrirod <patrirod@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 18:10:06 by patrirod          #+#    #+#             */
/*   Updated: 2026/11/20 18:10:07 by patrirod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ra(t_stack **a, t_config *cfg)
{
	rotate(a);
	write(1, "ra\n", 3);
	if (cfg)
	{
		cfg->ra_count++;
		cfg->total_ops++;
	}
}

void	rb(t_stack **b, t_config *cfg)
{
	rotate(b);
	write(1, "rb\n", 3);
	if (cfg)
	{
		cfg->rb_count++;
		cfg->total_ops++;
	}
}

void	rr(t_stack **a, t_stack **b, t_config *cfg)
{
	rotate(a);
	rotate(b);
	write(1, "rr\n", 3);
	if (cfg)
	{
		cfg->rr_count++;
		cfg->total_ops++;
	}
}
