/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   identifier_parser.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bmassot <bmassot@student.42.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 00:00:00 by bmassot          #+#    #+#             */
/*   Updated: 2026/06/17 00:00:00 by bmassot         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

static int	process_color_id(t_map_info *map, char *line, int i, char id)
{
	if (!check_color(line, i + 2))
		return ((map->error_code = COLOR_INVALID), 0);
	if (!extract_color_values(map, line, i + 2, id))
		return (0);
	return (1);
}

int	extract_identifier_data(t_map_info *map, char *line, int i)
{
	while (line[i] == ' ' || line[i] == '\t')
		i++;
	if (ft_strncmp(&line[i], "NO", 2) == 0)
		return (process_texture_id(map, line, i, 'N'));
	else if (ft_strncmp(&line[i], "SO", 2) == 0)
		return (process_texture_id(map, line, i, 'S'));
	else if (ft_strncmp(&line[i], "WE", 2) == 0)
		return (process_texture_id(map, line, i, 'W'));
	else if (ft_strncmp(&line[i], "EA", 2) == 0)
		return (process_texture_id(map, line, i, 'E'));
	else if (ft_strncmp(&line[i], "F ", 2) == 0)
		return (process_color_id(map, line, i, 'F'));
	else if (ft_strncmp(&line[i], "C ", 2) == 0)
		return (process_color_id(map, line, i, 'C'));
	return (1);
}
