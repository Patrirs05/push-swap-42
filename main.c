/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 11:38:46 by marvin            #+#    #+#             */
/*   Updated: 2026/11/28 11:38:46 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	init_config(t_config *cfg)
{
	unsigned char	*ptr;
	size_t			i;

	ptr = (unsigned char *)cfg;
	i = 0;
	while (i < sizeof(t_config))
	{
		ptr[i] = 0;
		i++;
	}
}

static int	is_sorted(t_stack *stack)
{
	while (stack && stack->next)
	{
		if (stack->value > stack->next->value)
			return (0);
		stack = stack->next;
	}
	return (1);
}

static void	sort_stack(t_stack **stack_a, t_stack **stack_b, t_config *cfg)
{
	if (cfg->strategy == 1)
		selection_sort(stack_a, stack_b, cfg);
	else if (cfg->strategy == 2)
		sort_with_chunks(stack_a, stack_b, cfg);
	else if (cfg->strategy == 3)
		sort_radix(stack_a, stack_b, cfg);
	else
		adaptive_sort(stack_a, stack_b, cfg);
}

int	main(int argc, char **argv)
{
	t_stack		*stack_a;
	t_stack		*stack_b;
	t_config	cfg;

	if (argc < 2)
		return (0);
	init_config(&cfg);
	stack_a = parse_args(argc, argv, &cfg);
	if (!stack_a || cfg.error)
	{
		free_stack(&stack_a);
		write(2, "Error\n", 6);
		return (1);
	}
	stack_b = NULL;
	cfg.disorder = compute_disorder(stack_a);
	if (!is_sorted(stack_a))
		sort_stack(&stack_a, &stack_b, &cfg);
	if (cfg.bench)
		print_bench(&cfg);
	free_stack(&stack_a);
	free_stack(&stack_b);
	return (0);
}
