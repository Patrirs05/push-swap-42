/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memset.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: patrirod <patrirod@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/23 12:40:17 by patrirod          #+#    #+#             */
/*   Updated: 2026/10/04 18:50:48 by patrirod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
//#include <stdio.h>

//Used to fill a memory block with a specific constant value
//It must fill a memory block byte by byte
//The target memory may contain garbage or arbitrary data, 
//so looking for a '\0' would cause the function to stop prematurely 
//or attempt to read restricted memory. 
//You should rely solely on the limit n.
void	*ft_memset(void *s, int c, size_t n)
{
	size_t			i;
	unsigned char	*ptr;

	ptr = (unsigned char *) s;
	i = 0;
	while (i < n)
	{
		ptr[i] = (unsigned char)c;
		i++;
	}
	return (s);
}

/*int	main(void)
{
	char	str[10];

	ft_memset(str, 'A', 5);
	str[5] = '\0';

	printf("%s\n", str);

	return (0);
}*/