/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_extractor.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bmassot <bmassot@student.42.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 00:00:00 by bmassot          #+#    #+#             */
/*   Updated: 2026/06/17 00:00:00 by bmassot         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

static char	*get_texture_path(t_map_info *map, char id)
{
	if (id == 'N')
		return (map->colors.north);
	if (id == 'S')
		return (map->colors.south);
	if (id == 'W')
		return (map->colors.west);
	if (id == 'E')
		return (map->colors.east);
	return (NULL);
}

static void	assign_texture_path(t_map_info *map, char *path, char id)
{
	if (id == 'N')
		map->colors.north = path;
	else if (id == 'S')
		map->colors.south = path;
	else if (id == 'W')
		map->colors.west = path;
	else if (id == 'E')
		map->colors.east = path;
}

int	extract_texture_path(t_map_info *map, char *line, int i, char id)
{
	int		start;
	int		end;
	int		len;
	char	*path;

	while (line[i] == ' ' || line[i] == '\t')
		i++;
	start = i;
	while (line[i] && line[i] != ' ' && line[i] != '\t' && line[i] != '\n')
		i++;
	end = i;
	len = end - start;
	if (len <= 0)
		return (0);
	path = malloc(sizeof(char) * (len + 1));
	if (!path)
		return ((map->error_code = FAILED_MEMORY_ALLOCATION), 0);
	ft_strlcpy(path, &line[start], len + 1);
	assign_texture_path(map, path, id);
	return (1);
}

int	process_texture_id(t_map_info *map, char *line, int i, char id)
{
	char	*path;

	if (!check_texture(line, i + 2))
		return ((map->error_code = TEXTURE_INVALID), 0);
	if (!extract_texture_path(map, line, i + 2, id))
		return (0);
	path = get_texture_path(map, id);
	if (!path || !check_path(path))
	{
		free(path);
		if (id == 'N')
			map->colors.north = NULL;
		else if (id == 'S')
			map->colors.south = NULL;
		else if (id == 'W')
			map->colors.west = NULL;
		else if (id == 'E')
			map->colors.east = NULL;
		return ((map->error_code = TEXTURE_INVALID), 0);
	}
	return (1);
}
