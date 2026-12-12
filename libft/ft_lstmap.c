/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: patrirod <patrirod@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 08:57:13 by marvin            #+#    #+#             */
/*   Updated: 2026/10/04 18:43:15 by patrirod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
//#include <stdio.h>

/*void	*upper(void *content)
{
	char	*str;
	char	*new;
	int		i;

	str = (char *)content;
	new = malloc(6);
	if (!new)
		return (NULL);
	i = 0;
	while (str[i])
	{
		new[i] = toupper(str[i]);
		i++;
	}
	new[i] = '\0';
	return (new);
}

void	del(void *content)
{
	free(content);
}*/

//Iterate over the list ‘lst’ and apply the function ‘f’ to the
//content of each node. Create a resulting list by successively applying the
//function ‘f’ to each node. The function ‘del’ is used to delete the content
//of a node if necessary.
t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *))
{
	t_list	*lst_new;
	t_list	*node_new;
	void	*content_new;

	if (!lst || !f || !del)
		return (NULL);
	lst_new = NULL;
	while (lst != NULL)
	{
		content_new = f(lst->content);
		node_new = ft_lstnew(content_new);
		if (node_new == NULL)
		{
			del(content_new);
			ft_lstclear(&lst_new, del);
			return (NULL);
		}
		ft_lstadd_back(&lst_new, node_new);
		lst = lst->next;
	}
	return (lst_new);
}

/*int	main(void)
{
	t_list	a;
	t_list	b;
	t_list	c;
	t_list	*new_list;

	a.content = "hola";
	a.next = &b;

	b.content = "mundo";
	b.next = &c;

	c.content = "libft";
	c.next = NULL;

	new_list = ft_lstmap(&a, upper, del);

	while (new_list)
	{
		printf("%s\n", (char *)new_list->content);
		new_list = new_list->next;
	}

	return (0);
}*/