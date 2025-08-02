/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miwehbe <miwehbe@student.42beirut.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/30 13:25:16 by miwehbe           #+#    #+#             */
/*   Updated: 2025/08/02 19:16:56 by miwehbe          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include "minilibx-linux/mlx.h"
# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>
# include <stdio.h>
# include "get_next_line/get_next_line.h"

typedef struct s_game
{
	void	*mlx;
	void	*win;
	char	**map;
	int		map_width;
	int		map_height;
	int		player_x;
	int		player_y;
	int		collectibles;
	int		moves;
	void	*img_player;
	void	*img_wall;
	void	*img_floor;
	void	*img_collect;
	void	*img_exit;
}	t_game;

int		check_extension(char *filename);
int		ft_error(char *msg);
int		is_rectangular(char **map, int height, int width);
int		is_surrounded_by_walls(char **map, int height, int width);
int		check_characters(char **map, int height, int width);
int		validate_map(t_game *game);
int		close_window(void *param);
int		is_valid_char(char ch, int *p, int *e, int *c);
char	**read_map(char *filename, t_game *game);
size_t	ft_strlen(const char *s);
void	load_textures(t_game *game);
void	put_tile(t_game *game, void *img, int x, int y);
void	render_map(t_game *game);
void	ft_putchar_fd(char c, int fd);
void	ft_putstr_fd(char *s, int fd);
void	ft_putnbr_fd(int n, int fd);
void	to_up(t_game *game);
void	to_down(t_game *game);
void	to_left(t_game *game);
void	to_right(t_game *game);
void	exit_game(t_game *game);
int		handle_input(int keycode, t_game *game);
void	display_moves(t_game *game);
char	*ft_itoa(int n);
char	**duplicate_map(char **map, int height);
void	flood_fill(char **map, int x, int y);
int		is_reachable(char **map, int height);
int		check_reachability(char **map, int height);

#endif
