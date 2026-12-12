/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstnew.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: patrirod <patrirod@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/29 13:23:07 by patrirod          #+#    #+#             */
/*   Updated: 2026/10/04 18:44:53 by patrirod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
//#include <stdio.h>

//Allocates memory and returns a new node. The ‘content’ variable is 
//initialized with the content of the ‘content’ parameter, 
///while the ‘next’ variable is initialized to NULL.
t_list	*ft_lstnew(void *content)
{
	t_list	*node;

	node = (t_list *)malloc(sizeof(t_list));
	if (!node)
		return (NULL);
	node->content = content;
	node->next = NULL;
	return (node);
}

/*int	main(void)
{
	t_list	*node;

	node = ft_lstnew("Hola");

	printf("%s\n", (char *)node->content);

	free(node);

	return (0);
}*/