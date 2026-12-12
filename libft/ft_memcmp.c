/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcmp.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: patrirod <patrirod@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/27 13:20:37 by marvin            #+#    #+#             */
/*   Updated: 2026/10/04 18:47:47 by patrirod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
//#include <stdio.h>

//function compares the first n bytes (each interpreted as unsigned char) 
//of the memory areas s1 and s2
int	ft_memcmp(const void *s1, const void *s2, size_t n)
{
	size_t				i;
	const unsigned char	*str1;
	const unsigned char	*str2;

	if (n == 0)
		return (0);
	i = 0;
	str1 = (const unsigned char *)s1;
	str2 = (const unsigned char *)s2;
	while (i < n)
	{
		if (str1[i] != str2[i])
			return (str1[i] - str2[i]);
		i++;
	}
	return (0);
}
/*int	main(void)
{
	printf("%d\n", ft_memcmp("Hola", "Hola", 4));
	printf("%d\n", ft_memcmp("Hola", "Holi", 4));
	printf("%d\n", ft_memcmp("Holi", "Hola", 4));
	printf("%d\n", ft_memcmp("Hola", "Mundo", 4));
	printf("%d\n", ft_memcmp("Hola", "Holi", 3));

	return (0);
}*/