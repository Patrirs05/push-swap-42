/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstiter.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: patrirod <patrirod@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/29 16:11:53 by patrirod          #+#    #+#             */
/*   Updated: 2026/10/04 18:39:58 by patrirod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
//#include <stdio.h>

/*static void	print(void *content)
{
	printf("%s\n", (char *)content);
}*/

//Iterate over the list ‘lst’ and apply the function ‘f’ to the
//content of each node.
void	ft_lstiter(t_list *lst, void (*f)(void *))
{
	if (!lst || !f)
		return ;
	while (lst != NULL)
	{
		f(lst->content);
		lst = lst->next;
	}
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

	ft_lstiter(&a, print);

	return (0);
}*/