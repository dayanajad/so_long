/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_moves_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dbinti-m <dbinti-m@student.42kl.edu.my>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 00:44:52 by dbinti-m          #+#    #+#             */
/*   Updated: 2025/10/02 00:45:19 by dbinti-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

void	update_moves_bonus(t_game_bonus *game)
{
	game->moves = game->moves + 1;
}

static int	can_move_bonus(t_game_bonus *game, int next_x, int next_y)
{
	if (game->map[next_y][next_x] == '1')
		return (0);
	if (game->map[next_y][next_x] == 'E' && game->collectibles > 0)
		return (0);
	return (1);
}

void	move_player_bonus(t_game_bonus *game, int dx, int dy)
{
	int	next_x;
	int	next_y;

	next_x = game->player_x + dx;
	next_y = game->player_y + dy;
	if (can_move_bonus(game, next_x, next_y))
		process_move_bonus(game, next_x, next_y);
}

int	handle_keypress_bonus(int keycode, t_game_bonus *game)
{
	if (keycode == 65307)
		exit_game_bonus(game);
	if (keycode == 119)
		move_player_bonus(game, 0, -1);
	if (keycode == 115)
		move_player_bonus(game, 0, 1);
	if (keycode == 97)
		move_player_bonus(game, -1, 0);
	if (keycode == 100)
		move_player_bonus(game, 1, 0);
	return (0);
}
