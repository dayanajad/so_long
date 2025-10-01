/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flood_fill_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dbinti-m <dbinti-m@student.42kl.edu.my>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 00:53:09 by dbinti-m          #+#    #+#             */
/*   Updated: 2025/10/02 03:48:58 by dbinti-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

static void	flood_fill_recursive(char **map, t_game_bonus *game, int x, int y)
{
	if (y < 0 || y >= game->map_height || x < 0 || x >= game->map_width)
		return ;
	if (map[y][x] == '1' || map[y][x] == 'F' || map[y][x] == 'X'
		|| map[y][x] == 'E')
		return ;
	map[y][x] = 'F';
	flood_fill_recursive(map, game, x + 1, y);
	flood_fill_recursive(map, game, x - 1, y);
	flood_fill_recursive(map, game, x, y + 1);
	flood_fill_recursive(map, game, x, y - 1);
}

static int	is_exit_reachable_bonus(char **map, t_game_bonus *game)
{
	int	row;
	int	col;

	row = 0;
	while (row < game->map_height)
	{
		col = 0;
		while (col < game->map_width)
		{
			if (game->map[row][col] == 'E')
			{
				if ((row > 0 && map[row - 1][col] == 'F')
					|| (row < game->map_height - 1 && map[row + 1][col] == 'F')
					|| (col > 0 && map[row][col - 1] == 'F')
					|| (col < game->map_width - 1 && map[row][col + 1] == 'F'))
					return (1);
			}
			col++;
		}
		row++;
	}
	return (0);
}

static int	is_path_valid_bonus(char **map, t_game_bonus *game)
{
	int	row;
	int	col;

	row = 0;
	while (row < game->map_height)
	{
		col = 0;
		while (col < game->map_width)
		{
			if (map[row][col] == 'C')
				return (0);
			col++;
		}
		row++;
	}
	if (!is_exit_reachable_bonus(map, game))
		return (0);
	return (1);
}

static char	**duplicate_map_bonus(t_game_bonus *game)
{
	char	**copy;
	int		i;

	i = 0;
	copy = malloc(sizeof(char *) * (game->map_height + 1));
	if (!copy)
		return (NULL);
	while (i < game->map_height)
	{
		copy[i] = ft_strdup(game->map[i]);
		if (!copy[i])
		{
			while (--i >= 0)
				free(copy[i]);
			free(copy);
			return (NULL);
		}
		i++;
	}
	copy[i] = NULL;
	return (copy);
}

int	check_path_bonus(t_game_bonus *game)
{
	char	**map_copy;
	int		is_valid;

	if (!game || !game->map)
		return (0);
	map_copy = duplicate_map_bonus(game);
	if (!map_copy)
		return (0);
	flood_fill_recursive(map_copy, game, game->player_x, game->player_y);
	is_valid = is_path_valid_bonus(map_copy, game);
	free_map_bonus(map_copy);
	return (is_valid);
}
