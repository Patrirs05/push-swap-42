/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_front.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: patrirod <patrirod@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/29 14:40:55 by patrirod          #+#    #+#             */
/*   Updated: 2026/10/04 18:37:04 by patrirod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
//#include <stdio.h>

//Add the node ‘new’ to the beginning of the list ‘lst’.
void	ft_lstadd_front(t_list **lst, t_list *new)
{
	if (!lst || !new)
		return ;
	new->next = *lst;
	*lst = new;
}

/*int	main(void)
{
	t_list	a;
	t_list	b;
	t_list	*lst;

	a.content = "Hola";
	a.next = NULL;

	b.content = "Mundo";
	b.next = NULL;

	lst = &a;

	ft_lstadd_front(&lst, &b);

	printf("%s\n", (char *)lst->content);
	printf("%s\n", (char *)lst->next->content);

	return (0);
}*/