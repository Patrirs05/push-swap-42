/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstsize.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: patrirod <patrirod@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/29 15:11:22 by patrirod          #+#    #+#             */
/*   Updated: 2026/10/04 18:45:45 by patrirod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
//#include <stdio.h>

//Counts the number of nodes in a list.
unsigned int	ft_lstsize(t_list *lst)
{
	t_list			*current;
	unsigned int	count;

	if (!lst)
		return (0);
	current = lst;
	count = 0;
	while (current != NULL)
	{
		current = current->next;
		count++;
	}
	return (count);
}

/*int	main(void)
{
	t_list	a;
	t_list	b;
	t_list	c;

	a.content = "Hola";
	a.next = &b;

	b.content = "Mundo";
	b.next = &c;

	c.content = "42";
	c.next = NULL;

	printf("%u\n", ft_lstsize(&a));

	return (0);
}*/