/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validator.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dbinti-m <dbinti-m@student.42kl.edu.my>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 00:04:48 by dbinti-m          #+#    #+#             */
/*   Updated: 2025/10/02 02:54:50 by dbinti-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	count_map_char(t_game *game, char c)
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

static int	check_walls(t_game *game)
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

static int	check_characters(t_game *game)
{
	int	i;
	int	j;

	i = 0;
	while (game->map[i])
	{
		j = 0;
		while (game->map[i][j])
		{
			if (!ft_strchr("01CEP", game->map[i][j]))
				return (0);
			j++;
		}
		i++;
	}
	return (1);
}

static void	validate_content_counts(t_game *game)
{
	if (check_characters(game) == 0)
		error_exit("Map contains invalid characters.");
	if (count_map_char(game, 'P') == 0)
		error_exit("No player");
	if (count_map_char(game, 'P') > 1)
		error_exit("Duplicate player");
	if (count_map_char(game, 'E') == 0)
		error_exit("No exit");
	if (count_map_char(game, 'E') > 1)
		error_exit("Duplicate exit");
	game->collectibles = count_map_char(game, 'C');
	if (game->collectibles < 1)
		error_exit("No object");
}

void	validate_map(t_game *game)
{
	int		i;
	size_t	width;

	i = 0;
	if (!game->map || !game->map[0])
		error_exit("Map is empty or could not be read.");
	width = ft_strlen(game->map[0]);
	while (game->map[i])
	{
		if (ft_strlen(game->map[i]) != width)
			error_exit("Map is not rectangular.");
		i++;
	}
	game->map_width = width;
	game->map_height = i;
	if (check_walls(game) == 0)
		error_exit("Map is not closed by walls.");
	validate_content_counts(game);
	find_player(game);
	if (check_path(game) == 0)
		error_exit("Map has an invalid path.");
}
