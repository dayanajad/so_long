/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validator_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dbinti-m <dbinti-m@student.42kl.edu.my>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 00:43:47 by dbinti-m          #+#    #+#             */
/*   Updated: 2025/10/02 00:55:31 by dbinti-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

static int	count_map_char(t_game_bonus *game, char c)
{
	int	i;
	int	j;
	int	count;

	i = 0;
	count = 0;
	while (game->map[i])
	{
		j = 0;
		while (game->map[i][j])
		{
			if (game->map[i][j] == c)
				count++;
			j++;
		}
		i++;
	}
	return (count);
}

static int	count_map_elements(t_game_bonus *game)
{
	int	p_count;
	int	e_count;

	p_count = count_map_char(game, 'P');
	e_count = count_map_char(game, 'E');
	game->collectibles = count_map_char(game, 'C');
	if (p_count == 1 && e_count == 1 && game->collectibles >= 1)
		return (1);
	return (0);
}

static int	check_walls(t_game_bonus *game)
{
	int	i;
	int	j;

	i = 0;
	while (i < game->map_height)
	{
		j = 0;
		if (i == 0 || i == game->map_height - 1)
		{
			while (game->map[i][j])
			{
				if (game->map[i][j] != '1')
					return (0);
				j++;
			}
		}
		if (game->map[i][0] != '1' || game->map[i][game->map_width - 1] != '1')
			return (0);
		i++;
	}
	return (1);
}

void	validate_map_bonus(t_game_bonus *game)
{
	int		i;
	size_t	width;

	i = 0;
	width = ft_strlen(game->map[0]);
	while (game->map[i])
	{
		if (ft_strlen(game->map[i]) != width)
			error_exit_bonus("Map is not rectangular.");
		i++;
	}
	game->map_width = width;
	game->map_height = i;
	if (!check_walls(game))
		error_exit_bonus("Map is not closed by walls.");
	if (!count_map_elements(game))
		error_exit_bonus("Map has invalid number of P, E, or C elements.");
	find_player_and_enemy_bonus(game);
	if (!check_path_bonus(game))
		error_exit_bonus("Map has unreachable collectibles or exit.");
}
