/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flood_fill.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dbinti-m <dbinti-m@student.42kl.edu.my>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/18 00:00:21 by dbinti-m          #+#    #+#             */
/*   Updated: 2025/10/02 02:37:21 by dbinti-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	flood_fill(char **map, t_game *game, int x, int y)
{
	if (y < 0 || y >= game->map_height || x < 0 || x >= game->map_width)
		return ;
	if (map[y][x] == '1' || map[y][x] == 'F' || map[y][x] == 'E')
		return ;
	map[y][x] = 'F';
	flood_fill(map, game, x + 1, y);
	flood_fill(map, game, x - 1, y);
	flood_fill(map, game, x, y + 1);
	flood_fill(map, game, x, y - 1);
}

static int	is_exit_reachable(char **map, t_game *game)
{
	int	i;
	int	j;

	i = 0;
	while (i < game->map_height)
	{
		j = 0;
		while (j < game->map_width)
		{
			if (game->map[i][j] == 'E')
			{
				if ((i > 0 && map[i - 1][j] == 'F')
					|| (i < game->map_height - 1 && map[i + 1][j] == 'F')
					|| (j > 0 && map[i][j - 1] == 'F')
					|| (j < game->map_width - 1 && map[i][j + 1] == 'F'))
					return (1);
			}
			j++;
		}
		i++;
	}
	return (0);
}

static int	is_path_valid(char **map, t_game *game)
{
	int	i;
	int	j;

	i = 0;
	while (i < game->map_height)
	{
		j = 0;
		while (j < game->map_width)
		{
			if (map[i][j] == 'C')
				return (0);
			j++;
		}
		i++;
	}
	if (!is_exit_reachable(map, game))
		return (0);
	return (1);
}

static char	**duplicate_map(t_game *game)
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

int	check_path(t_game *game)
{
	char	**map_copy;
	int		is_valid;

	map_copy = duplicate_map(game);
	if (!map_copy)
		return (0);
	flood_fill(map_copy, game, game->player_x, game->player_y);
	is_valid = is_path_valid(map_copy, game);
	free_map(map_copy);
	return (is_valid);
}
