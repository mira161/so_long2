/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miwehbe <miwehbe@student.42beirut.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/30 13:25:51 by miwehbe           #+#    #+#             */
/*   Updated: 2025/08/01 23:30:16 by miwehbe          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	check_extension(char *filename)
{
	int	i;

	i = 0;
	while (filename[i])
		i++;
	if (i < 5)
		return (0);
	if (filename[i - 4] == '.' && filename[i - 3] == 'b' &&
		filename[i - 2] == 'e' && filename[i - 1] == 'r')
		return (1);
	return (0);
}

int	ft_error(char *msg)
{
	while (*msg)
		write(2, msg++, 1);
	write(2, "\n", 1);
	return (1);
}

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}
