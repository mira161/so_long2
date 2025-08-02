/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miwehbe <miwehbe@student.42beirut.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/30 13:26:25 by miwehbe           #+#    #+#             */
/*   Updated: 2025/08/02 20:35:37 by miwehbe          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	is_rectangular(char **map, int height, int width)
{
	int	i;
	int	len;

	i = 0;
	while (i < height)
	{
		len = ft_strlen(map[i]);
		if (len != width)
			return (0);
		i++;
	}
	return (1);
}

int	is_surrounded_by_walls(char **map, int height, int width)
{
	int	i;
	int	j;

	i = 0;
	while (i < height)
	{
		if (map[i][0] != '1' || map[i][width - 1] != '1')
			return (0);
		i++;
	}
	j = 0;
	while (j < width)
	{
		if (map[0][j] != '1' || map[height - 1][j] != '1')
			return (0);
		j++;
	}
	return (1);
}

int	is_valid_char(char ch, int *p, int *e, int *c)
{
	if (ch == 'P')
		(*p)++;
	else if (ch == 'E')
		(*e)++;
	else if (ch == 'C')
		(*c)++;
	else if (ch != '1' && ch != '0')
		return (0);
	return (1);
}

int	check_characters(char **map, int height, int width)
{
	int	i;
	int	j;
	int	p;
	int	e;
	int	c;

	p = 0;
	e = 0;
	c = 0;
	i = 0;
	while (i < height)
	{
		j = 0;
		while (j < width)
		{
			if (!is_valid_char(map[i][j], &p, &e, &c))
				return (0);
			j++;
		}
		i++;
	}
	return (p == 1 && e == 1 && c >= 1);
}

int	validate_map(t_game *game)
{
	if (!is_rectangular(game->map, game->map_height, game->map_width))
		return (ft_error("Error: Map is not rectangular"));
	if (!is_surrounded_by_walls(game->map,
			game->map_height, game->map_width))
		return (ft_error("Error: Map is not surrounded by walls"));
	if (!check_characters(game->map,
			game->map_height, game->map_width))
		return (ft_error("Error: Map has invalid characters"));
	if (!check_reachability(game->map, game->map_height))
		return (ft_error("Error: Not all collectibles or exit are reachable"));
	return (0);
}
