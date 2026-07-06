/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bmassot <bmassot@student.42.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 00:00:00 by bmassot          #+#    #+#             */
/*   Updated: 2026/06/17 00:00:00 by bmassot         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

static int	validate_map_characters(t_map_info *map, int start_line)
{
	int	i;
	int	j;
	int	player_count;

	i = start_line;
	player_count = 0;
	while (map->file[i])
	{
		j = 0;
		while (map->file[i][j])
		{
			if (map->file[i][j] == 'N' || map->file[i][j] == 'S'
				|| map->file[i][j] == 'W' || map->file[i][j] == 'E')
				player_count++;
			else if (map->file[i][j] != '0' && map->file[i][j] != '1'
				&& map->file[i][j] != ' ' && map->file[i][j] != '\t'
				&& map->file[i][j] != '\n')
				return ((map->error_code = INVALID_MAP), 0);
			j++;
		}
		i++;
	}
	if (player_count != 1)
		return ((map->error_code = INVALID_MAP), 0);
	return (check_walls_and_player(map, start_line, i - start_line));
}

static int	parse_line(t_map_info *map, int *in_map, int *map_start, int i)
{
	if (check_empty_line(map->file[i]))
	{
		if (*in_map == 1)
			*in_map = 2;
		return (1);
	}
	if (check_identifier_type(map->file[i]) > 0)
	{
		if (*in_map)
			return ((map->error_code = INVALID_MAP), 0);
		return (extract_identifier_data(map, map->file[i], 0));
	}
	if (*in_map == 2)
		return ((map->error_code = INVALID_MAP), 0);
	if (!(*in_map))
	{
		*in_map = 1;
		*map_start = i;
	}
	return (1);
}

int	parsing_map(t_map_info *map)
{
	int	i;
	int	in_map;
	int	map_start;

	i = 0;
	in_map = 0;
	map_start = -1;
	while (map->file[i])
	{
		if (!parse_line(map, &in_map, &map_start, i))
			return (0);
		i++;
	}
	if (map_start == -1)
		return ((map->error_code = MAP_EMPTY), 0);
	return (validate_map_characters(map, map_start));
}
