/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_loader_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dbinti-m <dbinti-m@student.42kl.edu.my>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 00:46:46 by dbinti-m          #+#    #+#             */
/*   Updated: 2025/10/02 03:36:28 by dbinti-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

static void	*load_texture(t_game_bonus *game, char *path)
{
	void	*img;
	int		w;
	int		h;

	w = TILE_SIZE;
	h = TILE_SIZE;
	img = mlx_xpm_file_to_image(game->mlx, path, &w, &h);
	if (!img)
		error_exit_bonus("Failed to load texture file.");
	return (img);
}

static void	fill_background_bonus(t_game_bonus *game, char *addr, int bpp,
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

static void	create_background_bonus(t_game_bonus *game)
{
	char	*addr;
	int		bpp;
	int		line_len;
	int		endian;

	game->bg_img = mlx_new_image(game->mlx, game->map_width * TILE_SIZE,
			game->map_height * TILE_SIZE);
	addr = mlx_get_data_addr(game->bg_img, &bpp, &line_len, &endian);
	fill_background_bonus(game, addr, bpp, line_len);
}

static void	load_animated_textures(t_game_bonus *game)
{
	game->img.player_frames[0] = load_texture(game, "textures/player_0.xpm");
	game->img.player_frames[1] = load_texture(game, "textures/player_1.xpm");
	game->img.enemy_frames[0] = load_texture(game, "textures/enemy_0.xpm");
	game->img.enemy_frames[1] = load_texture(game, "textures/enemy_1.xpm");
}

void	load_textures_bonus(t_game_bonus *game)
{
	create_background_bonus(game);
	game->img.wall = load_texture(game, "textures/wall.xpm");
	game->img.floor = load_texture(game, "textures/floor.xpm");
	game->img.collectible = load_texture(game, "textures/collect_0.xpm");
	game->img.exit = load_texture(game, "textures/exit.xpm");
	load_animated_textures(game);
}
