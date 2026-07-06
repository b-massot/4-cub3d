/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ajeanren & bmassot                         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/04 16:13:24 by ajeanren          #+#    #+#             */
/*   Updated: 2026/06/08 00:00:00 by bmassot         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

void	free_file_array(char **file)
{
	int	i;

	if (!file)
		return ;
	i = 0;
	while (file[i] != NULL)
	{
		free(file[i]);
		i++;
	}
	free(file);
}

void	free_map_colors(t_map_color *colors)
{
	if (colors->north)
		free(colors->north);
	if (colors->south)
		free(colors->south);
	if (colors->west)
		free(colors->west);
	if (colors->east)
		free(colors->east);
	if (colors->floor)
		free(colors->floor);
	if (colors->ceiling)
		free(colors->ceiling);
}

void	free_map_info(t_map_info *map)
{
	if (!map)
		return ;
	if (map->file)
	{
		free_file_array(map->file);
		map->file = NULL;
	}
	if (map->grid)
	{
		free_file_array(map->grid);
		map->grid = NULL;
	}
	free_map_colors(&map->colors);
	if (map->fd > 0)
		close(map->fd);
	free(map);
}

static void	destroy_mlx_images(t_game *game)
{
	int	i;

	if (game->img.ptr)
	{
		mlx_destroy_image(game->mlx, game->img.ptr);
		game->img.ptr = NULL;
	}
	i = 0;
	while (i < 4)
	{
		if (game->textures[i].ptr)
		{
			mlx_destroy_image(game->mlx, game->textures[i].ptr);
			game->textures[i].ptr = NULL;
		}
		i++;
	}
}

void	free_game(t_game *game)
{
	if (!game)
		return ;
	destroy_mlx_images(game);
	if (game->win)
	{
		mlx_destroy_window(game->mlx, game->win);
		game->win = NULL;
	}
	if (game->mlx)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
		game->mlx = NULL;
	}
	if (game->map_info)
	{
		free_map_info(game->map_info);
		game->map_info = NULL;
	}
}
