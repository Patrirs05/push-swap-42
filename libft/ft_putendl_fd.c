/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putendl_fd.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: patrirod <patrirod@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/29 12:47:48 by patrirod          #+#    #+#             */
/*   Updated: 2026/10/04 18:52:08 by patrirod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
//#include <stdio.h>

//Sends the string ‘s’ to the given file descriptor followed by a newline.
void	ft_putendl_fd(char *s, int fd)
{
	if (!s)
		return ;
	write(fd, s, ft_strlen(s));
	ft_putchar_fd('\n', fd);
}

/*int	main(void)
{
	ft_putendl_fd("Hola mundo", 1);
	ft_putendl_fd("42 Madrid", 1);

	return (0);
}*/