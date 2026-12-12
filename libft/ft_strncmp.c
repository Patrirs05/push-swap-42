/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strncmp.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: patrirod <patrirod@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/27 12:40:40 by marvin            #+#    #+#             */
/*   Updated: 2026/10/04 19:01:22 by patrirod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
//#include <stdio.h>

//it only compares the first (at most) n bytes of s1 and s2.
//It returns an integer less than, equal to, or greater than
//zero if s1 is found, respectively, to be less than, to match,
//or be greater than s2.
int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	size_t	i;

	i = 0;
	if (n == 0)
		return (0);
	while (i < n - 1 && s1[i] != '\0' && s1[i] == s2[i])
		i++;
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

/*int	main(void)
{
	printf("%d\n", ft_strncmp("Hola", "Hola", 4));
	printf("%d\n", ft_strncmp("Hola", "Holi", 4));
	printf("%d\n", ft_strncmp("Holi", "Hola", 4));
	printf("%d\n", ft_strncmp("Hola", "Mundo", 4));
	printf("%d\n", ft_strncmp("Hola", "Holi", 3));

	return (0);
}*/