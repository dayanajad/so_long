/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parser_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dbinti-m <dbinti-m@student.42kl.edu.my>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 00:40:44 by dbinti-m          #+#    #+#             */
/*   Updated: 2025/10/02 02:34:08 by dbinti-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

static int	check_file_extension(char *filename)
{
	int	len;

	len = ft_strlen(filename);
	if (len <= 4)
		return (0);
	if (ft_strncmp(filename + len - 4, ".ber", 4) != 0)
		return (0);
	return (1);
}

static void	read_map_lines(int fd, char **temp_map)
{
	char	*line;
	int		i;

	i = 0;
	line = get_next_line(fd);
	while (line)
	{
		temp_map[i] = ft_strtrim(line, "\n");
		free(line);
		i++;
		line = get_next_line(fd);
	}
	temp_map[i] = NULL;
}

int	parse_map_bonus(t_game_bonus *game, char *filename)
{
	int		fd;
	char	**temp_map;

	if (!check_file_extension(filename))
		error_exit_bonus("Invalid file or extension.");
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		error_exit_bonus("Could not open file.");
	temp_map = (char **)malloc(sizeof(char *) * 1000);
	if (!temp_map)
		error_exit_bonus("Map memory allocation failed.");
	read_map_lines(fd, temp_map);
	close(fd);
	game->map = temp_map;
	return (0);
}
