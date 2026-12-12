/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcpy.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: patrirod <patrirod@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/24 12:46:51 by patrirod          #+#    #+#             */
/*   Updated: 2026/10/04 18:48:14 by patrirod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
//#include <stdio.h>

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	size_t				i;
	const unsigned char	*ptr_src;
	unsigned char		*ptr_dest;

	if (!dest && !src)
		return (NULL);
	i = 0;
	ptr_src = (const unsigned char *) src;
	ptr_dest = (unsigned char *) dest;
	while (i < n)
	{
		ptr_dest[i] = ptr_src[i];
		i++;
	}
	return (dest);
}

/*int	main(void)
{
	char	dest[20];

	ft_memcpy(dest, "Hola mundo", 11);
	dest[11] = '\0';

	printf("%s\n", dest);

	return (0);
}*/