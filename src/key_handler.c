/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_handler.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dbinti-m <dbinti-m@student.42kl.edu.my>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/01 23:50:58 by dbinti-m          #+#    #+#             */
/*   Updated: 2025/10/01 23:51:03 by dbinti-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	handle_keypress_continuous(int keycode, t_game *game)
{
	if (keycode == 65307)
		exit_game(game);
	if (keycode == 119)
		game->key_w = 1;
	if (keycode == 115)
		game->key_s = 1;
	if (keycode == 97)
		game->key_a = 1;
	if (keycode == 100)
		game->key_d = 1;
	return (0);
}

int	handle_keyrelease(int keycode, t_game *game)
{
	if (keycode == 119)
		game->key_w = 0;
	if (keycode == 115)
		game->key_s = 0;
	if (keycode == 97)
		game->key_a = 0;
	if (keycode == 100)
		game->key_d = 0;
	return (0);
}

int	game_loop(t_game *game)
{
	static int	counter;

	counter++;
	if (counter % 8000 != 0)
		return (0);
	if (game->key_w)
		move_player(game, 0, -1);
	if (game->key_s)
		move_player(game, 0, 1);
	if (game->key_a)
		move_player(game, -1, 0);
	if (game->key_d)
		move_player(game, 1, 0);
	return (0);
}
