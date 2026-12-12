/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstclear.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: patrirod <patrirod@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/29 16:08:24 by patrirod          #+#    #+#             */
/*   Updated: 2026/10/04 18:37:42 by patrirod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
//#include <stdio.h>

void	ft_lstclear(t_list **lst, void (*del)(void *))
{
	t_list	*current;
	t_list	*next_node;

	if (!lst || !del)
		return ;
	current = *lst;
	while (current != NULL)
	{
		next_node = current->next;
		del(current->content);
		free(current);
		current = next_node;
	}
	*lst = NULL;
}

/*int	main(void)
{
	t_list	*a;
	t_list	*b;
	t_list	*c;
	t_list	*lst;

	a = malloc(sizeof(t_list));
	b = malloc(sizeof(t_list));
	c = malloc(sizeof(t_list));

	a->content = malloc(10);
	b->content = malloc(10);
	c->content = malloc(10);

	a->next = b;
	b->next = c;
	c->next = NULL;

	lst = a;

	printf("Antes: %p\n", (void *)lst);

	ft_lstclear(&lst, del);

	printf("Después: %p\n", (void *)lst);

	return (0);
}*/