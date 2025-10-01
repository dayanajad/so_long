/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dbinti-m <dbinti-m@student.42kl.edu.my>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 00:51:56 by dbinti-m          #+#    #+#             */
/*   Updated: 2025/10/02 03:36:55 by dbinti-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

static void	destroy_player_frames(t_game_bonus *game)
{
	int	i;

	i = 0;
	while (i < 2)
	{
		if (game->img.player_frames[i])
			mlx_destroy_image(game->mlx, game->img.player_frames[i]);
		i++;
	}
}

static void	destroy_enemy_frames(t_game_bonus *game)
{
	int	i;

	i = 0;
	while (i < 2)
	{
		if (game->img.enemy_frames[i])
			mlx_destroy_image(game->mlx, game->img.enemy_frames[i]);
		i++;
	}
}

static void	destroy_basic_images(t_game_bonus *game)
{
	if (game->img.wall)
		mlx_destroy_image(game->mlx, game->img.wall);
	if (game->img.floor)
		mlx_destroy_image(game->mlx, game->img.floor);
	if (game->img.collectible)
		mlx_destroy_image(game->mlx, game->img.collectible);
	if (game->img.exit)
		mlx_destroy_image(game->mlx, game->img.exit);
}

int	exit_game_bonus(t_game_bonus *game)
{
	if (game->bg_img)
		mlx_destroy_image(game->mlx, game->bg_img);
	destroy_basic_images(game);
	destroy_player_frames(game);
	destroy_enemy_frames(game);
	if (game->map)
		free_map_bonus(game->map);
	if (game->win)
		mlx_destroy_window(game->mlx, game->win);
	if (game->mlx)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
	}
	exit(0);
}
