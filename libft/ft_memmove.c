/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: patrirod <patrirod@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/24 13:16:12 by patrirod          #+#    #+#             */
/*   Updated: 2026/10/04 18:48:47 by patrirod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
//#include <stdio.h>

// function  copies n bytes from memory area src to memory
// area dest. se compara la posición de los punteros dest y src
void	*ft_memmove(void *dest, const void *src, size_t n)
{
	size_t				i;
	const unsigned char	*ptr_src;
	unsigned char		*ptr_dest;

	if (!dest && !src)
		return (NULL);
	ptr_src = (const unsigned char *) src;
	ptr_dest = (unsigned char *) dest;
	if (ptr_dest > ptr_src)
	{
		i = n;
		while (i-- > 0)
			ptr_dest[i] = ptr_src[i];
	}
	else
	{
		i = 0;
		while (i < n)
		{
			ptr_dest[i] = ptr_src[i];
			i++;
		}
	}
	return (dest);
}

/*int	main(void)
{
	char	str[] = "Hola mundo";

	printf("Antes: %s\n", str);

	ft_memmove(str + 5, str, 5);
	str[10] = '\0';

	printf("Después: %s\n", str);

	return (0);
}*/