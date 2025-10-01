/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_map.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dbinti-m <dbinti-m@student.42kl.edu.my>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/01 23:50:34 by dbinti-m          #+#    #+#             */
/*   Updated: 2025/10/01 23:50:45 by dbinti-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	*get_texture(t_game *game, char c)
{
	if (c == '1')
		return (game->wall_img);
	else if (c == 'P')
		return (game->player_img);
	else if (c == 'C')
		return (game->collect_img);
	else if (c == 'E')
		return (game->exit_img);
	else
		return (game->floor_img);
}

void	put_image(t_game *game, void *img, int x, int y)
{
	mlx_put_image_to_window(game->mlx, game->win, img, x, y);
}

int	render_map(t_game *game)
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
			img = get_texture(game, game->map[y][x]);
			put_image(game, img, x * TILE_SIZE, y * TILE_SIZE);
			x++;
		}
		y++;
	}
	return (0);
}
