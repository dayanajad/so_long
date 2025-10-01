/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dbinti-m <dbinti-m@student.42kl.edu.my>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 00:49:21 by dbinti-m          #+#    #+#             */
/*   Updated: 2025/10/02 00:50:19 by dbinti-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

static void	*get_texture_bonus(t_game_bonus *game, char c)
{
	if (c == '1')
		return (game->img.wall);
	if (c == 'P')
		return (game->img.player_frames[game->current_frame]);
	if (c == 'C')
		return (game->img.collectible);
	if (c == 'E')
		return (game->img.exit);
	if (c == 'X')
		return (game->img.enemy_frames[game->current_frame]);
	return (game->img.floor);
}

static void	put_image_bonus(t_game_bonus *game, void *img, int x, int y)
{
	mlx_put_image_to_window(game->mlx, game->win, img, x, y);
}

static void	render_move_counter_bonus(t_game_bonus *game)
{
	char	*moves_str;
	char	*full_str;

	moves_str = ft_itoa(game->moves);
	full_str = ft_strjoin("Moves: ", moves_str);
	mlx_string_put(game->mlx, game->win, 10, 20, 0xFFFFFF, full_str);
	free(moves_str);
	free(full_str);
}

int	render_map_bonus(t_game_bonus *game)
{
	int		x;
	int		y;
	void	*img;

	mlx_clear_window(game->mlx, game->win);
	mlx_put_image_to_window(game->mlx, game->win, game->bg_img, 0, 0);
	y = 0;
	while (y < game->map_height)
	{
		x = 0;
		while (x < game->map_width)
		{
			img = get_texture_bonus(game, game->map[y][x]);
			put_image_bonus(game, img, x * TILE_SIZE, y * TILE_SIZE);
			x++;
		}
		y++;
	}
	render_move_counter_bonus(game);
	return (0);
}
