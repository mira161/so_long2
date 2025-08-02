/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miwehbe <miwehbe@student.42beirut.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/30 13:28:45 by miwehbe           #+#    #+#             */
/*   Updated: 2025/08/01 23:23:01 by miwehbe          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	init_game(t_game *game, char *map_file)
{
	game->map = read_map(map_file, game);
	if (!game->map)
		return (ft_error("Error reading map"));
	if (validate_map(game))
		return (1);
	game->mlx = mlx_init();
	if (!game->mlx)
		return (ft_error("Failed to initialize mlx"));
	game->win = mlx_new_window(game->mlx,
			game->map_width * 64, game->map_height * 64, "so_long");
	if (!game->win)
		return (ft_error("Failed to create window"));
	load_textures(game);
	game->moves = 0;
	render_map(game);
	return (0);
}

int	main(int argc, char **argv)
{
	t_game	game;

	if (argc != 2)
		return (ft_error("should be file .ber"));
	if (!check_extension(argv[1]))
		return (ft_error("Map must have .ber extension"));
	if (init_game(&game, argv[1]))
		return (1);
	mlx_key_hook(game.win, handle_input, &game);
	mlx_hook(game.win, 17, 0, close_window, &game);
	mlx_loop(game.mlx);
	return (0);
}
