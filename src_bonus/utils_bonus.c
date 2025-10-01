/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dbinti-m <dbinti-m@student.42kl.edu.my>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 01:09:12 by dbinti-m          #+#    #+#             */
/*   Updated: 2025/10/02 01:10:34 by dbinti-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

void	error_exit_bonus(char *msg)
{
	ft_putendl_fd("Error", 2);
	ft_putendl_fd(msg, 2);
	exit(1);
}

void	free_map_bonus(char **map)
{
	int	i;

	i = 0;
	if (!map)
		return ;
	while (map[i])
	{
		free(map[i]);
		i++;
	}
	free(map);
}

static void	check_and_set_coords(t_game_bonus *game, int x, int y)
{
	if (game->map[y][x] == 'P')
	{
		game->player_x = x;
		game->player_y = y;
	}
	if (game->map[y][x] == 'X')
	{
		game->enemy_x = x;
		game->enemy_y = y;
	}
}

void	find_player_and_enemy_bonus(t_game_bonus *game)
{
	int	x;
	int	y;

	y = 0;
	game->enemy_x = -1;
	game->enemy_y = -1;
	while (y < game->map_height)
	{
		x = 0;
		while (x < game->map_width)
		{
			check_and_set_coords(game, x, y);
			x++;
		}
		y++;
	}
}
