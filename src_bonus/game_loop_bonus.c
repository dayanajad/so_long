/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_loop_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dbinti-m <dbinti-m@student.42kl.edu.my>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 00:48:18 by dbinti-m          #+#    #+#             */
/*   Updated: 2025/10/02 03:45:43 by dbinti-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

int	game_loop_bonus(t_game_bonus *game)
{
	static int	counter;
	int			should_render;

	counter++;
	should_render = 0;
	if (counter % 8000 == 0)
	{
		move_enemy_bonus(game);
		should_render = 1;
	}
	if (counter % 6000 == 0)
	{
		game->current_frame = (game->current_frame + 1) % 2;
		should_render = 1;
	}
	if (should_render)
		render_map_bonus(game);
	if (counter > 100000)
		counter = 0;
	return (0);
}
