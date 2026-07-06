/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_main.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bmassot <bmassot@student.42.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 00:00:00 by bmassot          #+#    #+#             */
/*   Updated: 2026/06/17 00:00:00 by bmassot         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

int	parsing_map(t_map_info *map);

int	read_map(t_map_info *map)
{
	if (!fill_file_array(map))
		return (0);
	if (!check_map_validity(map))
		return (0);
	if (!parsing_map(map))
		return (0);
	return (1);
}

int	init_map(t_map_info *map, char *str)
{
	map->fd = open(str, O_RDONLY);
	if (map->fd == -1)
		return (0);
	close(map->fd);
	map->validity = 1;
	map->error_code = -1;
	map->path = str;
	map->height = count_lines(str);
	map->file = ft_calloc(map->height + 1, sizeof(char *));
	if (!map->file)
		return (0);
	if (!read_map(map))
	{
		map->validity = -1;
		return (0);
	}
	return (1);
}
