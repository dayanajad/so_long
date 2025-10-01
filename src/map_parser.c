/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parser.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dbinti-m <dbinti-m@student.42kl.edu.my>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 00:04:02 by dbinti-m          #+#    #+#             */
/*   Updated: 2025/10/02 03:08:56 by dbinti-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	check_map_file(char *filename)
{
	int	len;
	int	i;

	if (!filename)
		return (0);
	len = ft_strlen(filename);
	if (len < 5)
		return (0);
	i = len - 1;
	while (i >= 0 && filename[i] != '/')
	{
		i--;
	}
	if (filename[i + 1] == '.')
		return (0);
	if (ft_strncmp(filename + len - 4, ".ber", 4) != 0)
		return (0);
	return (1);
}

int	parse_map(t_game *game, char *filename)
{
	int		fd;
	char	*line;
	int		i;
	char	**temp_map;

	if (check_map_file(filename) == 0)
		error_exit("Invalid file or extension.");
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		error_exit("Could not open file.");
	i = 0;
	temp_map = (char **)malloc(sizeof(char *) * 1000);
	line = get_next_line(fd);
	while (line)
	{
		temp_map[i] = ft_strtrim(line, "\n");
		free(line);
		i++;
		line = get_next_line(fd);
	}
	temp_map[i] = NULL;
	close(fd);
	game->map = temp_map;
	return (0);
}
