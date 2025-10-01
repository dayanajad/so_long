/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dbinti-m <dbinti-m@student.42kl.edu.my>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/18 00:53:48 by dbinti-m          #+#    #+#             */
/*   Updated: 2025/10/02 02:52:41 by dbinti-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H
# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h>
# include <mlx.h>
# include "libft.h"

# define TILE_SIZE 64

typedef struct s_game
{
	void	*mlx;
	void	*win;
	char	**map;
	int		player_x;
	int		player_y;
	int		map_width;
	int		map_height;
	int		collectibles;
	int		moves;
	void	*wall_img;
	void	*floor_img;
	void	*player_img;
	void	*collect_img;
	void	*exit_img;
	int		key_w;
	int		key_a;
	int		key_s;
	int		key_d;
	void	*bg_img;
}				t_game;

// map_parser.c
int		parse_map(t_game *game, char *filename);
int		check_map_file(char *filename);

// map_validator.c
void	validate_map(t_game *game);

// init_textures.c
void	load_textures(t_game *game);

// render_map.c
int		render_map(t_game *game);
void	*get_texture(t_game *game, char c);
void	put_image(t_game *game, void *img, int x, int y);

// player_moves.c
int		handle_keypress(int key_code, t_game *game);
void	move_player(t_game *game, int dx, int dy);

// key_handler.c
int		handle_keypress_continuous(int keycode, t_game *game);
int		handle_keyrelease(int keycode, t_game *game);
int		game_loop(t_game *game);

// so_long.c
int		exit_game(t_game *game);

// utils.c
void	error_exit(char *msg);
void	find_player(t_game *game);
void	free_map(char **map);

// flood_fill.c
int		check_path(t_game *game);

#endif
