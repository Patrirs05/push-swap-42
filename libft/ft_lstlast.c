/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstlast.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: patrirod <patrirod@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/29 15:21:18 by patrirod          #+#    #+#             */
/*   Updated: 2026/10/04 18:40:32 by patrirod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
//#include <stdio.h>

//Returns the last node of the list.
t_list	*ft_lstlast(t_list *lst)
{
	if (!lst)
		return (NULL);
	while (lst->next != NULL)
		lst = lst->next;
	return (lst);
}

/*int	main(void)
{
	t_list	a;
	t_list	b;
	t_list	c;
	t_list	*last;

	a.content = "Hola";
	a.next = &b;

	b.content = "Mundo";
	b.next = &c;

	c.content = "Final";
	c.next = NULL;

	last = ft_lstlast(&a);

	printf("%s\n", (char *)last->content);

	return (0);
}*/