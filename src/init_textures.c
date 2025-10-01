/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_textures.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dbinti-m <dbinti-m@student.42kl.edu.my>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/01 23:58:08 by dbinti-m          #+#    #+#             */
/*   Updated: 2025/10/01 23:58:15 by dbinti-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	fill_background_color(t_game *game, char *addr, int bpp,
		int line_len)
{
	int	x;
	int	y;
	int	offset;

	y = 0;
	while (y < game->map_height * TILE_SIZE)
	{
		x = 0;
		while (x < game->map_width * TILE_SIZE)
		{
			offset = (y * line_len + x * (bpp / 8));
			*(unsigned int *)(addr + offset) = 0x537c50;
			x++;
		}
		y++;
	}
}

static void	create_background(t_game *game)
{
	char	*addr;
	int		bpp;
	int		line_len;
	int		endian;

	game->bg_img = mlx_new_image(game->mlx, game->map_width * TILE_SIZE,
			game->map_height * TILE_SIZE);
	addr = mlx_get_data_addr(game->bg_img, &bpp, &line_len, &endian);
	fill_background_color(game, addr, bpp, line_len);
}

static void	load_game_textures(t_game *game, int w, int h)
{
	game->wall_img = mlx_xpm_file_to_image(game->mlx,
			"textures/wall.xpm", &w, &h);
	if (!game->wall_img)
		error_exit("Failed to load wall.xpm texture.");
	game->floor_img = mlx_xpm_file_to_image(game->mlx,
			"textures/floor.xpm", &w, &h);
	if (!game->floor_img)
		error_exit("Failed to load floor.xpm texture.");
	game->player_img = mlx_xpm_file_to_image(game->mlx,
			"textures/player_0.xpm", &w, &h);
	if (!game->player_img)
		error_exit("Failed to load player_0.xpm texture.");
	game->collect_img = mlx_xpm_file_to_image(game->mlx,
			"textures/collect_0.xpm", &w, &h);
	if (!game->collect_img)
		error_exit("Failed to load collect_0.xpm texture.");
	game->exit_img = mlx_xpm_file_to_image(game->mlx,
			"textures/exit.xpm", &w, &h);
	if (!game->exit_img)
		error_exit("Failed to load exit.xpm texture.");
}

void	load_textures(t_game *game)
{
	int	w;
	int	h;

	w = TILE_SIZE;
	h = TILE_SIZE;
	create_background(game);
	load_game_textures(game, w, h);
}
