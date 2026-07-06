/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color_extractor.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bmassot <bmassot@student.42.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 00:00:00 by bmassot          #+#    #+#             */
/*   Updated: 2026/06/17 00:00:00 by bmassot         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

static int	read_color_value(char *line, int *pos);

static int	skip_sep(char *line, int *pos, int count)
{
	while (line[*pos] == ' ' || line[*pos] == '\t')
		(*pos)++;
	if (count < 2 && line[*pos] != ',')
		return (0);
	if (count < 2)
		(*pos)++;
	while (line[*pos] == ' ' || line[*pos] == '\t')
		(*pos)++;
	return (1);
}

int	check_color(char *line, int pos)
{
	int	count;
	int	value;

	count = 0;
	while (line[pos] == ' ' || line[pos] == '\t')
		pos++;
	while (count < 3)
	{
		if (line[pos] < '0' || line[pos] > '9')
			return (0);
		value = read_color_value(line, &pos);
		if (value < 0 || value > 255)
			return (0);
		if (!skip_sep(line, &pos, count))
			return (0);
		count++;
	}
	if (line[pos] != '\0' && line[pos] != '\n')
		return (0);
	return (1);
}

static int	read_color_value(char *line, int *pos)
{
	int	value;

	value = 0;
	while (line[*pos] >= '0' && line[*pos] <= '9')
	{
		value = value * 10 + (line[*pos] - '0');
		(*pos)++;
	}
	return (value);
}

static void	store_color(int *color, int *pos, char *line, int index)
{
	color[index] = read_color_value(line, pos);
	while (line[*pos] == ' ' || line[*pos] == '\t')
		(*pos)++;
	if (index < 2 && line[*pos] == ',')
		(*pos)++;
	while (line[*pos] == ' ' || line[*pos] == '\t')
		(*pos)++;
}

int	extract_color_values(t_map_info *map, char *line, int i, char id)
{
	int	*color;
	int	j;

	color = malloc(sizeof(int) * 3);
	if (!color)
		return ((map->error_code = FAILED_MEMORY_ALLOCATION), 0);
	j = 0;
	while (j < 3)
	{
		while (line[i] == ' ' || line[i] == '\t')
			i++;
		store_color(color, &i, line, j++);
	}
	if (id == 'F')
		map->colors.floor = color;
	else
		map->colors.ceiling = color;
	return (1);
}
