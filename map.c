/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miwehbe <miwehbe@student.42beirut.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/30 13:24:33 by miwehbe           #+#    #+#             */
/*   Updated: 2025/08/02 20:47:47 by miwehbe          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include "get_next_line.h"

static void	remove_newline(char *line)
{
	int	len;

	len = ft_strlen(line);
	if (len > 0)
	{
		if (line[len - 1] == '\n' || line[len - 1] == '\r')
			line[len - 1] = '\0';
		if (len > 1 && (line[len - 2] == '\r' || line[len - 2] == '\n'))
			line[len - 2] = '\0';
	}
}

static char	**resize_map(char **map, int *capacity)
{
	char	**new_map;

	*capacity *= 2;
	new_map = realloc(map, sizeof(char *) * (*capacity));
	if (!new_map)
		return (NULL);
	return (new_map);
}

static int	read_lines(int fd, char ***map, int *capacity)
{
	char	*line;
	char	**new_map;
	int		i;

	i = 0;
	line = get_next_line(fd);
	while (line)
	{
		if (i >= *capacity)
		{
			new_map = resize_map(*map, capacity);
			if (!new_map)
				return (-1);
			*map = new_map;
		}
		remove_newline(line);
		(*map)[i++] = line;
		line = get_next_line(fd);
	}
	(*map)[i] = NULL;
	return (i);
}

char	**read_map(char *filename, t_game *game)
{
	int		fd;
	char	**map;
	int		capacity;
	int		height;

	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (NULL);
	capacity = 16;
	map = malloc(sizeof(char *) * capacity);
	if (!map)
		return (NULL);
	height = read_lines(fd, &map, &capacity);
	close(fd);
	if (height < 0)
		return (NULL);
	game->map_height = height;
	if (height > 0)
		game->map_width = ft_strlen(map[0]);
	return (map);
}
