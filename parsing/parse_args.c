/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: patrirod <patrirod@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 18:10:30 by patrirod          #+#    #+#             */
/*   Updated: 2026/11/20 18:10:33 by patrirod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	process_split(t_stack **stack, char **nums)
{
	int	j;

	j = 0;
	if (!nums || !nums[0])
		return (0);
	while (nums[j])
	{
		if (!add_number(stack, nums[j]))
			return (0);
		j++;
	}
	return (1);
}

t_stack	*parse_args(int argc, char **argv, t_config *cfg)
{
	t_stack	*stack;
	char	**nums;
	int		i;

	stack = NULL;
	i = 1;
	while (i < argc)
	{
		if (!is_flag(argv[i], cfg))
		{
			nums = ft_split(argv[i], ' ');
			if (!process_split(&stack, nums))
			{
				free_split(nums);
				free_stack(&stack);
				return (NULL);
			}
			free_split(nums);
		}
		i++;
	}
	return (stack);
}



/*t_stack	*parse_args(int argc, char **argv)
{
	struct s_node	*stack;
	int				i;

	stack = NULL;
	i = 1;
	while (i < argc)
	{
		if (!add_number(&stack, argv[i]))
		{
			free_stack(&stack);
			write(2, "Error\n", 6);
			return (NULL);
		}
		i++;
	}
	return (stack);
}*/
