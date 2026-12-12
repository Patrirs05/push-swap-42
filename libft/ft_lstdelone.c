/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstdelone.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: patrirod <patrirod@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/29 15:51:39 by patrirod          #+#    #+#             */
/*   Updated: 2026/10/04 18:38:58 by patrirod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
//#include <stdio.h>

//It receives a node ‘lst’ as a parameter and frees the memory of its 
//content using the ‘del’ function provided as a parameter. 
//It also frees the node itself, but does not free the next node.
void	ft_lstdelone(t_list *lst, void (*del)(void *))
{
	if (!lst || !del)
		return ;
	del(lst->content);
	free(lst);
}

/*int	main(void)
{
	t_list	*node;

	node = malloc(sizeof(t_list));
	if (!node)
		return (1);

	node->content = malloc(10);
	if (!node->content)
	{
		free(node);
		return (1);
	}

	node->next = NULL;

	printf("Nodo creado correctamente\n");

	ft_lstdelone(node, del);

	printf("Nodo eliminado correctamente\n");

	return (0);
}*/