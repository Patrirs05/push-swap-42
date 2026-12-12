/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putstr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: patrirod <patrirod@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/29 12:45:21 by patrirod          #+#    #+#             */
/*   Updated: 2026/10/04 18:54:09 by patrirod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
//#include <stdio.h>

//Sends the string ‘s’ to the specified file descriptor.
void	ft_putstr_fd(char *s, int fd)
{
	if (!s)
		return ;
	write (fd, s, ft_strlen(s));
}

/*int	main(void)
{
	ft_putstr_fd("Hola mundo\n", 1);
	ft_putstr_fd("42\n", 1);

	return (0);
}*/