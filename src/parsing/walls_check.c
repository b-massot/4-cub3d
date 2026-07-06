/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   walls_check.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bmassot <bmassot@student.42.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 00:00:00 by bmassot          #+#    #+#             */
/*   Updated: 2026/06/17 00:00:00 by bmassot         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

static int	flood_fill(t_grid *g, int y, int x)
{
	if (y < 0 || y >= g->height || x < 0 || x >= g->width)
		return (0);
	if (g->grid[y][x] == '.' || g->grid[y][x] == '\0' || g->grid[y][x] == '\n')
		return (0);
	if (g->grid[y][x] == '1' || g->grid[y][x] == 'V')
		return (1);
	g->grid[y][x] = 'V';
	if (!flood_fill(g, y + 1, x))
		return (0);
	if (!flood_fill(g, y - 1, x))
		return (0);
	if (!flood_fill(g, y, x + 1))
		return (0);
	if (!flood_fill(g, y, x - 1))
		return (0);
	return (1);
}

static int	find_player(t_map_info *map, char **temp_grid, int height)
{
	int	i;
	int	j;
	int	p_x;
	int	p_y;

	p_y = -1;
	i = -1;
	while (++i < height)
	{
		j = -1;
		while (temp_grid[i][++j])
		{
			if (ft_strchr("NSWE", temp_grid[i][j]))
			{
				p_x = j;
				p_y = i;
				map->player_dir = temp_grid[i][j];
				map->player_x = (double)p_x;
				map->player_y = (double)p_y;
			}
		}
	}
	if (p_y == -1)
		return (0);
	return (1);
}

static char	**setup_temp_grid(char **file, int start, int height, int max_w)
{
	char	**temp;
	int		i;
	int		len;

	temp = malloc(sizeof(char *) * (height + 1));
	if (!temp)
		return (NULL);
	i = 0;
	while (i < height)
	{
		temp[i] = malloc(sizeof(char) * (max_w + 1));
		if (!temp[i])
			return (free_file_array(temp), NULL);
		ft_memset(temp[i], '.', max_w);
		temp[i][max_w] = '\0';
		len = ft_strlen(file[start + i]);
		if (len > 0 && file[start + i][len - 1] == '\n')
			len--;
		ft_memcpy(temp[i], file[start + i], len);
		i++;
	}
	temp[height] = NULL;
	return (temp);
}

int	check_walls_and_player(t_map_info *map, int start, int height)
{
	char	**temp_grid;
	t_grid	g;
	int		i;
	int		max_w;

	max_w = 0;
	i = -1;
	while (++i < height)
		if (ft_strlen(map->file[start + i]) > (size_t)max_w)
			max_w = ft_strlen(map->file[start + i]);
	temp_grid = setup_temp_grid(map->file, start, height, max_w);
	if (!temp_grid)
		return (0);
	if (!find_player(map, temp_grid, height))
		return (free_file_array(temp_grid), (map->error_code = INVALID_MAP), 0);
	g.grid = temp_grid;
	g.height = height;
	g.width = max_w;
	if (!flood_fill(&g, map->player_y, map->player_x))
		return (free_file_array(temp_grid), (map->error_code = INVALID_MAP), 0);
	map->width = max_w;
	map->height = height;
	map->grid = temp_grid;
	return (1);
}
