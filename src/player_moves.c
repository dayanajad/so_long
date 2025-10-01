/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_moves.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dbinti-m <dbinti-m@student.42kl.edu.my>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/01 23:51:22 by dbinti-m          #+#    #+#             */
/*   Updated: 2025/10/01 23:51:29 by dbinti-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	update_moves(t_game *game)
{
	game->moves = game->moves + 1;
	ft_putstr_fd("Moves: ", 1);
	ft_putnbr_fd(game->moves, 1);
	ft_putstr_fd("\n", 1);
}

static int	can_move(t_game *game, int next_x, int next_y)
{
	if (game->map[next_y][next_x] == '1')
		return (0);
	if (game->map[next_y][next_x] == 'E' && game->collectibles > 0)
		return (0);
	return (1);
}

static void	process_move(t_game *game, int next_x, int next_y)
{
	game->map[game->player_y][game->player_x] = '0';
	game->player_x = next_x;
	game->player_y = next_y;
	if (game->map[next_y][next_x] == 'C')
		game->collectibles = game->collectibles - 1;
	if (game->map[next_y][next_x] == 'E' && game->collectibles == 0)
		exit_game(game);
	game->map[next_y][next_x] = 'P';
	render_map(game);
	update_moves(game);
}

void	move_player(t_game *game, int dx, int dy)
{
	int	next_x;
	int	next_y;

	next_x = game->player_x + dx;
	next_y = game->player_y + dy;
	if (can_move(game, next_x, next_y))
		process_move(game, next_x, next_y);
}

int	handle_keypress(int keycode, t_game *game)
{
	if (keycode == 65307)
		exit_game(game);
	if (keycode == 119)
		move_player(game, 0, -1);
	if (keycode == 115)
		move_player(game, 0, 1);
	if (keycode == 97)
		move_player(game, -1, 0);
	if (keycode == 100)
		move_player(game, 1, 0);
	return (0);
}
