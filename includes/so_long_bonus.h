/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long_bonus.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dbinti-m <dbinti-m@student.42kl.edu.my>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/28 04:00:02 by dbinti-m          #+#    #+#             */
/*   Updated: 2025/10/02 03:35:23 by dbinti-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_BONUS_H
# define SO_LONG_BONUS_H

# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h>
# include <mlx.h>
# include "libft.h"

# define TILE_SIZE 64
# define IMG_SIZE 64

typedef struct s_img
{
	void	*wall;
	void	*floor;
	void	*collectible;
	void	*exit;
	void	*player_frames[2];
	void	*enemy_frames[2];
}	t_img;

typedef struct s_game_bonus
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
	t_img	img;
	int		current_frame;
	int		enemy_x;
	int		enemy_y;
	int		enemy_direction;
	void	*bg_img;
}	t_game_bonus;

// so_long_bonus.c
int		main(int argc, char **argv);

// exit_bonus.c
int		exit_game_bonus(t_game_bonus *game);

// utils_bonus.c
void	error_exit_bonus(char *msg);
void	free_map_bonus(char **map);
void	find_player_and_enemy_bonus(t_game_bonus *game);

// texture_loader_bonus.c
void	load_textures_bonus(t_game_bonus *game);

// map_parser_bonus.c
int		parse_map_bonus(t_game_bonus *game, char *filename);

// map_validator_bonus.c
void	validate_map_bonus(t_game_bonus *game);

// flood_fill_bonus.c
int		check_path_bonus(t_game_bonus *game);

// render_bonus.c
int		render_map_bonus(t_game_bonus *game);

// player_moves_bonus.c
void	move_player_bonus(t_game_bonus *game, int dx, int dy);
int		handle_keypress_bonus(int keycode, t_game_bonus *game);

// process_move_bonus.c
void	process_move_bonus(t_game_bonus *game, int next_x, int next_y);
void	update_moves_bonus(t_game_bonus *game);

// enemy_bonus.c
void	move_enemy_bonus(t_game_bonus *game);

// game_loop_bonus.c
int		game_loop_bonus(t_game_bonus *game);

#endif
