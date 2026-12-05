/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_bench.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 11:24:36 by marvin            #+#    #+#             */
/*   Updated: 2026/12/05 11:24:36 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	putnbr_err(int n)
{
	char	c;

	if (n >= 10)
		putnbr_err(n / 10);
	c = (n % 10) + '0';
	write(2, &c, 1);
}

static void	print_disorder_err(double disorder)
{
	int	int_part;
	int	dec_part;

	int_part = (int)(disorder * 100);
	dec_part = (int)((disorder * 10000) + 0.5) % 100;
	write(2, "[bench] disorder: ", 18);
	putnbr_err(int_part);
	write(2, ".", 1);
	if (dec_part < 10)
		write(2, "0", 1);
	putnbr_err(dec_part);
	write(2, "%\n", 2);
}

static void	print_strategy_err(t_config *cfg)
{
	write(2, "[bench] strategy: ", 18);
	if (cfg->strategy == 1)
		write(2, "Simple / O(n^2)\n", 16);
	else if (cfg->strategy == 2)
		write(2, "Medium / O(n√n)\n", 18);
	else if (cfg->strategy == 3)
		write(2, "Complex / O(n log n)\n", 21);
	else if (cfg->disorder < 0.2)
		write(2, "Adaptive / O(n)\n", 16);
	else if (cfg->disorder < 0.5)
		write(2, "Adaptive / O(n√n)\n", 20);
	else
		write(2, "Adaptive / O(n log n)\n", 22);
}

static void	print_ops_err(t_config *cfg)
{
	write(2, "[bench] sa: ", 12);
	putnbr_err(cfg->sa_count);
	write(2, " sb: ", 5);
	putnbr_err(cfg->sb_count);
	write(2, " ss: ", 5);
	putnbr_err(cfg->ss_count);
	write(2, " pa: ", 5);
	putnbr_err(cfg->pa_count);
	write(2, " pb: ", 5);
	putnbr_err(cfg->pb_count);
	write(2, "\n[bench] ra: ", 13);
	putnbr_err(cfg->ra_count);
	write(2, " rb: ", 5);
	putnbr_err(cfg->rb_count);
	write(2, " rr: ", 5);
	putnbr_err(cfg->rr_count);
	write(2, " rra: ", 6);
	putnbr_err(cfg->rra_count);
	write(2, " rrb: ", 6);
	putnbr_err(cfg->rrb_count);
	write(2, " rrr: ", 6);
	putnbr_err(cfg->rrr_count);
	write(2, "\n", 1);
}

void	print_bench(t_config *cfg)
{
	print_disorder_err(cfg->disorder);
	print_strategy_err(cfg);
	write(2, "[bench] total_ops: ", 19);
	putnbr_err(cfg->total_ops);
	write(2, "\n", 1);
	print_ops_err(cfg);
}
