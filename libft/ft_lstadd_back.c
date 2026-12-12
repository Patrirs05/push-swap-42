/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_back.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: patrirod <patrirod@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/29 15:26:32 by patrirod          #+#    #+#             */
/*   Updated: 2026/10/04 18:36:15 by patrirod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
//#include <stdio.h>

//Add the node ‘new’ to the end of the list ‘lst’.
void	ft_lstadd_back(t_list **lst, t_list *new)
{
	t_list	*last_node;

	if (!lst || !new)
		return ;
	if (*lst == NULL)
	{
		*lst = new;
		return ;
	}
	last_node = ft_lstlast(*lst);
	last_node->next = new;
}

/*int	main(void)
{
	t_list	a;
	t_list	b;
	t_list	c;
	t_list	*lst;

	a.content = "Hola";
	a.next = &b;

	b.content = "Mundo";
	b.next = NULL;

	c.content = "Final";
	c.next = NULL;

	lst = &a;

	ft_lstadd_back(&lst, &c);

	printf("%s\n", (char *)lst->content);
	printf("%s\n", (char *)lst->next->content);
	printf("%s\n", (char *)lst->next->next->content);

	return (0);
}*/