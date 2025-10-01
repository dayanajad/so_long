/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process_move_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dbinti-m <dbinti-m@student.42kl.edu.my>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 00:45:33 by dbinti-m          #+#    #+#             */
/*   Updated: 2025/10/02 00:46:30 by dbinti-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

static void	handle_enemy_collision(t_game_bonus *game, int next_x, int next_y)
{
	if (game->map[next_y][next_x] == 'X')
	{
		ft_putendl_fd("You were caught by an enemy! Game Over.", 1);
		exit_game_bonus(game);
	}
}

static void	handle_collectible(t_game_bonus *game, int next_x, int next_y)
{
	if (game->map[next_y][next_x] == 'C')
		game->collectibles = game->collectibles - 1;
	if (game->map[next_y][next_x] == 'E' && game->collectibles == 0)
	{
		ft_putendl_fd("You win!", 1);
		exit_game_bonus(game);
	}
}

void	process_move_bonus(t_game_bonus *game, int next_x, int next_y)
{
	handle_enemy_collision(game, next_x, next_y);
	game->map[game->player_y][game->player_x] = '0';
	game->player_x = next_x;
	game->player_y = next_y;
	handle_collectible(game, next_x, next_y);
	game->map[next_y][next_x] = 'P';
	render_map_bonus(game);
	update_moves_bonus(game);
}
