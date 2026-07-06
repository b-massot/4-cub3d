/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boris <boris@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/04 09:58:13 by ajeanren          #+#    #+#             */
/*   Updated: 2026/06/17 11:46:39 by boris            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

int	check_extension(char *str)
{
	int	len;

	len = ft_strlen(str);
	if (len < 5)
		return (0);
	if (ft_strncmp(&str[len - 4], ".cub", 4) == 0)
		return (1);
	return (0);
}

int	check_path(char *str)
{
	int		fd;

	fd = open(str, O_RDONLY);
	if (fd == -1)
		return (0);
	close(fd);
	return (1);
}

static int	get_id_index(char *line)
{
	int	i;

	i = 0;
	while (line[i] == ' ' || line[i] == '\t')
		i++;
	if (ft_strncmp(&line[i], "NO", 2) == 0)
		return (0);
	if (ft_strncmp(&line[i], "SO", 2) == 0)
		return (1);
	if (ft_strncmp(&line[i], "WE", 2) == 0)
		return (2);
	if (ft_strncmp(&line[i], "EA", 2) == 0)
		return (3);
	if (ft_strncmp(&line[i], "F ", 2) == 0)
		return (4);
	if (ft_strncmp(&line[i], "C ", 2) == 0)
		return (5);
	return (-1);
}

static int	process_identifiers(t_map_info *map, int *map_start)
{
	int	i;
	int	idx;
	int	found[6];

	i = -1;
	ft_memset(found, 0, sizeof(found));
	while (map->file[++i])
	{
		if (check_empty_line(map->file[i]))
			continue ;
		idx = get_id_index(map->file[i]);
		if (*map_start == -1 && idx >= 0 && found[idx])
			return ((map->error_code = DOUBLE_IDENTIFIERS), 0);
		if (*map_start == -1 && idx >= 0)
			found[idx] = 1;
		else if (*map_start == -1)
			*map_start = i;
	}
	if (!(found[0] && found[1] && found[2]
			&& found[3] && found[4] && found[5]))
		return ((map->error_code = TEXTURE_INVALID), 0);
	return (1);
}

int	check_map_validity(t_map_info *map)
{
	int	map_start;

	map_start = -1;
	if (!process_identifiers(map, &map_start))
		return (0);
	if (map_start == -1)
		return ((map->error_code = MAP_EMPTY), 0);
	return (1);
}
