/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: patrirod <patrirod@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/29 10:41:52 by patrirod          #+#    #+#             */
/*   Updated: 2026/10/04 19:04:37 by patrirod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
//#include <stdio.h>

//Allocates memory (using malloc(3)) and returns a copy of ‘s1’ with the
//characters from ‘set’ removed from the beginning and the end.
char	*ft_strtrim(char const *s1, char const *set)
{
	size_t	i;
	size_t	j;

	if (!s1 || !set)
		return (NULL);
	i = 0;
	j = ft_strlen(s1);
	while (s1[i] != '\0' && ft_strchr(set, s1[i]))
		i++;
	while (j > i && ft_strchr(set, s1[j - 1]))
		j--;
	return (ft_substr(s1, i, j - i));
}

/*int	main(void)
{
	char	*str;

	str = ft_strtrim("...Hola mundo...", ".");
	printf("%s\n", str);
	free(str);

	str = ft_strtrim("   Hola mundo   ", " ");
	printf("%s\n", str);
	free(str);

	str = ft_strtrim("xxxHola xxx", "x ");
	printf("%s\n", str);
	free(str);

	return (0);
}*/