/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: patrirod <patrirod@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/29 10:42:38 by patrirod          #+#    #+#             */
/*   Updated: 2026/10/04 19:03:00 by patrirod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
//#include <stdio.h>

//function locates the first occurrence of the  null-terminated
//string  little  in  the  string big, where not more than len characters are
//searched.
char	*ft_strnstr(const char *big, const char *little, size_t len)
{
	size_t	i;
	size_t	j;

	i = 0;
	if (little[i] == '\0')
		return ((char *)big);
	while (big[i] != '\0' && i < len)
	{
		j = 0;
		while (big[i + j] == little[j]
			&& little[j] != '\0' && (i + j) < len)
			j++;
		if (little[j] == '\0')
			return ((char *)&big[i]);
		i++;
	}
	return (NULL);
}

/*int	main(void)
{
	char	*result;

	result = ft_strnstr("Hola mundo", "mundo", 10);
	printf("%s\n", result);

	result = ft_strnstr("Hola mundo", "mundo", 5);
	printf("%s\n", result);

	result = ft_strnstr("Hola mundo", "xyz", 10);
	printf("%s\n", result);

	result = ft_strnstr("Hola mundo", "", 10);
	printf("%s\n", result);

	return (0);
}*/