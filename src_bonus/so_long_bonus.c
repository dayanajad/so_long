/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dbinti-m <dbinti-m@student.42kl.edu.my>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 00:39:49 by dbinti-m          #+#    #+#             */
/*   Updated: 2025/10/02 00:40:24 by dbinti-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

static void	init_game_vars(t_game_bonus *game)
{
	game->moves = 0;
	game->current_frame = 0;
	game->enemy_direction = 1;
	game->enemy_x = -1;
	game->enemy_y = -1;
}

static void	setup_mlx(t_game_bonus *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
		error_exit_bonus("Failed to initialize MLX.");
	game->win = mlx_new_window(game->mlx, game->map_width * TILE_SIZE,
			game->map_height * TILE_SIZE, "so_long_bonus");
	if (!game->win)
		error_exit_bonus("Failed to create window.");
}

static void	setup_hooks(t_game_bonus *game)
{
	mlx_hook(game->win, 2, 1L << 0, handle_keypress_bonus, game);
	mlx_hook(game->win, 17, 0, exit_game_bonus, game);
	mlx_loop_hook(game->mlx, game_loop_bonus, game);
}

int	main(int argc, char **argv)
{
	t_game_bonus	game;

	if (argc != 2)
		error_exit_bonus("Invalid number of arguments.");
	init_game_vars(&game);
	parse_map_bonus(&game, argv[1]);
	validate_map_bonus(&game);
	setup_mlx(&game);
	load_textures_bonus(&game);
	render_map_bonus(&game);
	setup_hooks(&game);
	mlx_loop(game.mlx);
	return (0);
}
