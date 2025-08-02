/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miwehbe <miwehbe@student.42beirut.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/02 18:34:48 by miwehbe           #+#    #+#             */
/*   Updated: 2025/08/02 18:34:48 by miwehbe          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	free_map(char **map)
{
	int	i;

	i = 0;
	if (!map)
		return ;
	while (map[i])
	{
		free(map[i]);
		i++;
	}
	free(map);
}

static int	find_player(char **map, int height, int *x, int *y)
{
	int	i;
	int	j;

	i = 0;
	while (i < height)
	{
		j = 0;
		while (map[i][j])
		{
			if (map[i][j] == 'P')
			{
				*x = j;
				*y = i;
				return (1);
			}
			j++;
		}
		i++;
	}
	return (0);
}

int	check_reachability(char **map, int height)
{
	char	**copy;
	int		x;
	int		y;
	int		result;

	copy = duplicate_map(map, height);
	if (!copy)
		return (0);
	if (!find_player(copy, height, &x, &y))
	{
		free_map(copy);
		return (0);
	}
	flood_fill(copy, x, y);
	result = is_reachable(copy, height);
	free_map(copy);
	return (result);
}
