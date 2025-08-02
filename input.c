/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miwehbe <miwehbe@student.42beirut.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 18:13:24 by miwehbe           #+#    #+#             */
/*   Updated: 2025/08/01 18:13:24 by miwehbe          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	handle_input(int keycode, t_game *game)
{
	if (keycode == 119) // W
		to_up(game);
	else if (keycode == 115) // S
		to_down(game);
	else if (keycode == 97) // A
		to_left(game);
	else if (keycode == 100) // D
		to_right(game);
	else if (keycode == 65307) // ESC
		exit_game(game);
	return (0);
}

void	display_moves(t_game *game)
{
	char	*str_moves;

	str_moves = ft_itoa(game->moves);
	if (!str_moves)
		return ;
	mlx_string_put(game->mlx, game->win, 10, 10, 0xFFFFFF, "Moves:");
	mlx_string_put(game->mlx, game->win, 70, 10, 0xFFFFFF, str_moves);

	free(str_moves);
}

static void	free_map(char **map)
{
	int	i;

	if (!map)
		return ;
	i = 0;
	while (map[i])
	{
		free(map[i]);
		i++;
	}
	free(map);
}

void	exit_game(t_game *game)
{
	free_map(game->map);
	if (game->img_player)
		mlx_destroy_image(game->mlx, game->img_player);
	if (game->img_wall)
		mlx_destroy_image(game->mlx, game->img_wall);
	if (game->img_floor)
		mlx_destroy_image(game->mlx, game->img_floor);
	if (game->img_collect)
		mlx_destroy_image(game->mlx, game->img_collect);
	if (game->img_exit)
		mlx_destroy_image(game->mlx, game->img_exit);
	if (game->win)
		mlx_destroy_window(game->mlx, game->win);
	exit(0);
}

int	close_window(void *param)
{
	exit_game((t_game *)param);
	return (0);
}
