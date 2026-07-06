/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_checks.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boris <boris@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 00:00:00 by boris            #+#    #+#             */
/*   Updated: 2026/06/17 00:00:00 by boris           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

static int	is_xpm_path(char *line, int start, int end)
{
	int	len;

	len = end - start;
	if (len < 4)
		return (0);
	if (ft_strncmp(&line[end - 4], ".xpm", 4) != 0)
		return (0);
	return (1);
}

int	check_texture(char *line, int pos)
{
	int	start;
	int	end;

	while (line[pos] == ' ' || line[pos] == '\t')
		pos++;
	start = pos;
	while (line[pos] && line[pos] != ' '
		&& line[pos] != '\t' && line[pos] != '\n')
		pos++;
	end = pos;
	if (start == end || !is_xpm_path(line, start, end))
		return (0);
	while (line[pos] == ' ' || line[pos] == '\t')
		pos++;
	if (line[pos] != '\0' && line[pos] != '\n')
		return (0);
	return (1);
}

int	check_identifier_type(char *line)
{
	int	i;

	i = 0;
	while (line[i] == ' ' || line[i] == '\t')
		i++;
	if (ft_strncmp(&line[i], "NO", 2) == 0)
		return (1);
	if (ft_strncmp(&line[i], "SO", 2) == 0)
		return (1);
	if (ft_strncmp(&line[i], "WE", 2) == 0)
		return (1);
	if (ft_strncmp(&line[i], "EA", 2) == 0)
		return (1);
	if (ft_strncmp(&line[i], "F ", 2) == 0)
		return (1);
	if (ft_strncmp(&line[i], "C ", 2) == 0)
		return (1);
	return (0);
}

int	check_empty_line(char *line)
{
	int	i;

	i = 0;
	while (line[i] == ' ' || line[i] == '\t')
		i++;
	if (line[i] == '\n' || line[i] == '\0')
		return (1);
	return (0);
}

int	get_value_start(char *line)
{
	int	i;

	i = 0;
	while (line[i] == ' ' || line[i] == '\t')
		i++;
	i += 2;
	while (line[i] == ' ' || line[i] == '\t')
		i++;
	return (i);
}
