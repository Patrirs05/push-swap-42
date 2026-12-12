/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: patrirod <patrirod@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/29 10:42:05 by patrirod          #+#    #+#             */
/*   Updated: 2026/10/04 19:04:01 by patrirod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
//#include <stdio.h>

//returns a pointer to the last occurrence of the character c in the string s
char	*ft_strrchr(const char *s, int c)
{
	int	i;

	i = ft_strlen(s);
	while (i >= 0)
	{
		if (s[i] == (char)c)
			return ((char *)&s[i]);
		i--;
	}
	return (NULL);
}

/*int	main(void)
{
	char	*result;

	result = ft_strrchr("Hola mundo", 'o');
	printf("%s\n", result);

	result = ft_strrchr("Hola mundo", 'a');
	printf("%s\n", result);

	result = ft_strrchr("Hola mundo", 'z');
	printf("%s\n", result);

	result = ft_strrchr("Hola mundo", '\0');
	printf("%s\n", result);

	return (0);
}*/