/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_init.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bmassot <bmassot@student.42.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 00:00:00 by bmassot          #+#    #+#             */
/*   Updated: 2026/06/17 00:00:00 by bmassot         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

static void	set_east_west(t_player *p, char dir)
{
	if (dir == 'E')
	{
		p->dir_x = 1.0;
		p->dir_y = 0.0;
		p->plane_x = 0.0;
		p->plane_y = 0.66;
	}
	else if (dir == 'W')
	{
		p->dir_x = -1.0;
		p->dir_y = 0.0;
		p->plane_x = 0.0;
		p->plane_y = -0.66;
	}
}

static void	set_player_direction(t_player *p, char dir)
{
	if (dir == 'N')
	{
		p->dir_x = 0.0;
		p->dir_y = -1.0;
		p->plane_x = 0.66;
		p->plane_y = 0.0;
	}
	else if (dir == 'S')
	{
		p->dir_x = 0.0;
		p->dir_y = 1.0;
		p->plane_x = -0.66;
		p->plane_y = 0.0;
	}
	else
		set_east_west(p, dir);
}

void	init_player(t_game *game, t_map_info *map_info)
{
	game->player.x = map_info->player_x + 0.5;
	game->player.y = map_info->player_y + 0.5;
	game->player.direction = map_info->player_dir;
	set_player_direction(&game->player, map_info->player_dir);
}

static void	setup_hooks(t_game *game)
{
	mlx_hook(game->win, 2, 1L << 0, key_press, game);
	mlx_hook(game->win, 3, 1L << 1, key_release, game);
	mlx_hook(game->win, 17, 0, close_window, game);
	mlx_loop_hook(game->mlx, loop_hook, game);
}

int	init_game(t_game *game, t_map_info *map_info)
{
	game->mlx = mlx_init();
	if (!game->mlx)
		return (write(2, "Error: mlx_init failed\n", 23), 0);
	game->win = mlx_new_window(game->mlx, WIN_W, WIN_H, "cub3D");
	if (!game->win)
		return (write(2, "Error: mlx_new_window failed\n", 29), 0);
	game->img.ptr = mlx_new_image(game->mlx, WIN_W, WIN_H);
	if (!game->img.ptr)
		return (write(2, "Error: mlx_new_image failed\n", 28), 0);
	game->img.addr = mlx_get_data_addr(game->img.ptr, &game->img.bpp,
			&game->img.line_len, &game->img.endian);
	if (!game->img.addr)
		return (write(2, "Error: mlx_get_data_addr failed\n", 32), 0);
	if (!load_textures(game, map_info))
		return (write(2, "Error: texture loading failed\n", 30), 0);
	init_player(game, map_info);
	game->map = map_info->grid;
	game->map_width = map_info->width;
	game->map_height = map_info->height;
	game->map_info = map_info;
	setup_hooks(game);
	return (1);
}
