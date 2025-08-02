/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miwehbe <miwehbe@student.42beirut.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/30 16:53:46 by miwehbe           #+#    #+#             */
/*   Updated: 2025/08/01 18:19:02 by miwehbe          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	load_textures(t_game *game)
{
	int	w;
	int	h;

	game->img_player = mlx_xpm_file_to_image(game->mlx,
			"assets/player.xpm", &w, &h);
	game->img_wall = mlx_xpm_file_to_image(game->mlx,
			"assets/wall.xpm", &w, &h);
	game->img_floor = mlx_xpm_file_to_image(game->mlx,
			"assets/border.xpm", &w, &h);
	game->img_collect = mlx_xpm_file_to_image(game->mlx,
			"assets/collectible.xpm", &w, &h);
	game->img_exit = mlx_xpm_file_to_image(game->mlx,
			"assets/exit.xpm", &w, &h);
	if (!game->img_player || !game->img_wall || !game->img_floor
		|| !game->img_collect || !game->img_exit)
		ft_error("Error: failed to load textures");
}

void	put_tile(t_game *game, void *img, int x, int y)
{
	mlx_put_image_to_window(game->mlx, game->win, img, x * 64, y * 64);
}

static void	draw_tile(t_game *game, char tile, int x, int y)
{
	if (tile == '1')
		put_tile(game, game->img_floor, x, y);
	else
		put_tile(game, game->img_wall, x, y);
	if (tile == 'P')
	{
		put_tile(game, game->img_player, x, y);
		game->player_x = x;
		game->player_y = y;
	}
	else if (tile == 'C')
		put_tile(game, game->img_collect, x, y);
	else if (tile == 'E')
		put_tile(game, game->img_exit, x, y);
}

void	render_map(t_game *game)
{
	int		x;
	int		y;
	char	tile;

	y = 0;
	while (y < game->map_height)
	{
		x = 0;
		while (x < game->map_width)
		{
			tile = game->map[y][x];
			draw_tile(game, tile, x, y);
			x++;
		}
		y++;
	}
	display_moves(game);
}
