/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: patrirod <patrirod@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/25 14:47:45 by marvin            #+#    #+#             */
/*   Updated: 2026/10/04 18:55:37 by patrirod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
//#include <stdio.h>

//returns a pointer to the first occurrence of the character c in the string s
char	*ft_strchr(const char *s, int c)
{
	while (*s)
	{
		if (*s == (char)c)
			return ((char *)s);
		s++;
	}
	if (*s == (char)c)
		return ((char *)s);
	return (NULL);
}

/*int	main(void)
{
	char	*result;

	result = ft_strchr("Hola mundo", 'm');
	printf("%s\n", result);

	result = ft_strchr("Hola mundo", 'z');
	printf("%s\n", result);

	result = ft_strchr("Hola mundo", '\0');
	printf("%s\n", result);

	return (0);
}*/