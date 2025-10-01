/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   enemy_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dbinti-m <dbinti-m@student.42kl.edu.my>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 00:50:36 by dbinti-m          #+#    #+#             */
/*   Updated: 2025/10/02 00:51:35 by dbinti-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

static void	check_player_collision_enemy(t_game_bonus *game, int next_x,
		int next_y)
{
	if (next_x == game->player_x && next_y == game->player_y)
	{
		ft_putendl_fd("You were caught by an enemy! Game Over.", 1);
		exit_game_bonus(game);
	}
}

static void	update_enemy_position(t_game_bonus *game, int next_x, int next_y)
{
	game->map[game->enemy_y][game->enemy_x] = '0';
	game->enemy_x = next_x;
	game->enemy_y = next_y;
	game->map[game->enemy_y][game->enemy_x] = 'X';
}

void	move_enemy_bonus(t_game_bonus *game)
{
	int	next_x;
	int	next_y;

	if (game->enemy_x <= 0 || game->enemy_y <= 0)
		return ;
	next_x = game->enemy_x + game->enemy_direction;
	next_y = game->enemy_y;
	check_player_collision_enemy(game, next_x, next_y);
	if (game->map[next_y][next_x] == '0')
	{
		update_enemy_position(game, next_x, next_y);
	}
	else
	{
		game->enemy_direction *= -1;
	}
}
