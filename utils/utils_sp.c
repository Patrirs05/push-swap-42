/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_sp.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: patrirod <patrirod@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 18:10:13 by patrirod          #+#    #+#             */
/*   Updated: 2026/11/20 18:10:14 by patrirod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sa(t_stack **a, t_config *cfg)
{
	swap(a);
	write(1, "sa\n", 3);
	if (cfg)
	{
		cfg->sa_count++;
		cfg->total_ops++;
	}
}

void	sb(t_stack **b, t_config *cfg)
{
	swap(b);
	write(1, "sb\n", 3);
	if (cfg)
	{
		cfg->sb_count++;
		cfg->total_ops++;
	}
}

void	ss(t_stack **a, t_stack **b, t_config *cfg)
{
	swap(a);
	swap(b);
	write(1, "ss\n", 3);
	if (cfg)
	{
		cfg->ss_count++;
		cfg->total_ops++;
	}
}

void	pa(t_stack **a, t_stack **b, t_config *cfg)
{
	push(b, a);
	write(1, "pa\n", 3);
	if (cfg)
	{
		cfg->pa_count++;
		cfg->total_ops++;
	}
}

void	pb(t_stack **a, t_stack **b, t_config *cfg)
{
	push(a, b);
	write(1, "pb\n", 3);
	if (cfg)
	{
		cfg->pb_count++;
		cfg->total_ops++;
	}
}
