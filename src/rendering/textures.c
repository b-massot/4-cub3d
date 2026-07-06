/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bmassot <bmassot@student.42.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 00:00:00 by bmassot          #+#    #+#             */
/*   Updated: 2026/06/17 00:00:00 by bmassot         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

static int	load_single_texture(t_game *game, char *path, int idx)
{
	int	width;
	int	height;

	game->textures[idx].ptr = mlx_xpm_file_to_image(game->mlx, path,
			&width, &height);
	if (!game->textures[idx].ptr)
		return (0);
	game->textures[idx].addr = mlx_get_data_addr(game->textures[idx].ptr,
			&game->textures[idx].bpp, &game->textures[idx].line_len,
			&game->textures[idx].endian);
	return (1);
}

static void	cleanup_failed_textures(t_game *game, int failed_idx)
{
	int	i;

	i = 0;
	while (i < failed_idx)
	{
		if (game->textures[i].ptr)
			mlx_destroy_image(game->mlx, game->textures[i].ptr);
		i++;
	}
}

int	load_textures(t_game *game, t_map_info *map_info)
{
	char	*paths[4];
	int		i;

	paths[0] = map_info->colors.north;
	paths[1] = map_info->colors.south;
	paths[2] = map_info->colors.west;
	paths[3] = map_info->colors.east;
	i = 0;
	while (i < 4)
	{
		if (!load_single_texture(game, paths[i], i))
		{
			cleanup_failed_textures(game, i);
			return (0);
		}
		i++;
	}
	return (1);
}
