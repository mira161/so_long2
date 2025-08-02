/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miwehbe <miwehbe@student.42beirut.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 18:03:36 by miwehbe           #+#    #+#             */
/*   Updated: 2025/08/01 18:03:36 by miwehbe          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	move_player(t_game *game, int new_x, int new_y)
{
	char	tile;

	tile = game->map[new_y][new_x];
	if (tile == '1')
		return ;
	if (tile == 'E' && game->collectibles > 0)
		return ;
	if (tile == 'C')
	{
		if (game->collectibles > 0)
			game->collectibles--;
		game->map[new_y][new_x] = '0';
	}
	game->map[game->player_y][game->player_x] = '0';
	game->map[new_y][new_x] = 'P';
	game->player_x = new_x;
	game->player_y = new_y;
	game->moves++;
	ft_putstr_fd("Move: ", 1);
	ft_putnbr_fd(game->moves, 1);
	ft_putchar_fd('\n', 1);
	render_map(game);
	if (tile == 'E' && game->collectibles == 0) exit_game(game);
}

void	to_up(t_game *game)
{
	move_player(game, game->player_x, game->player_y - 1);
}

void	to_down(t_game *game)
{
	move_player(game, game->player_x, game->player_y + 1);
}

void	to_left(t_game *game)
{
	move_player(game, game->player_x - 1, game->player_y);
}

void	to_right(t_game *game)
{
	move_player(game, game->player_x + 1, game->player_y);
}
