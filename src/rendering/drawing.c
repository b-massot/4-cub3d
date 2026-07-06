/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   drawing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bmassot <bmassot@student.42.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 00:00:00 by bmassot          #+#    #+#             */
/*   Updated: 2026/06/17 00:00:00 by bmassot         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

/*
** Fill one column background:
** ceiling from y=0 to ceiling_height-1, then floor below.
*/
void	draw_column_ceiling_floor(t_game *game, int x, int ceiling_height)
{
	int	y;
	int	ceiling_color;
	int	floor_color;

	if (!game->map_info->colors.ceiling || !game->map_info->colors.floor)
		return ;
	ceiling_color = rgb_to_color(game->map_info->colors.ceiling);
	floor_color = rgb_to_color(game->map_info->colors.floor);
	y = 0;
	while (y < ceiling_height)
		put_pixel(&game->img, x, y++, ceiling_color);
	y = ceiling_height;
	while (y < WIN_H)
		put_pixel(&game->img, x, y++, floor_color);
}

/*
** Convert hit position on wall face (0..1) to texture x.
** Flip x when needed so orientation stays coherent per side.
*/
static int	calc_tex_x(t_ray *ray, double wall_x)
{
	int	tex_x;

	tex_x = (int)(wall_x * TEX_SIZE);
	if (ray->side == 0 && ray->ray_dir_x > 0)
		tex_x = TEX_SIZE - tex_x - 1;
	if (ray->side == 1 && ray->ray_dir_y < 0)
		tex_x = TEX_SIZE - tex_x - 1;
	return (tex_x);
}

/*
** Prepare all projected values for one wall slice:
** on-screen range, impact coordinate, texture index, and sampling step.
*/
static void	setup_draw_data(t_game *game, t_ray *ray, t_draw_data *d)
{
	d->line_height = (int)(WIN_H / ray->perp_wall_dist);
	d->draw_start = -d->line_height / 2 + WIN_H / 2;
	d->draw_end = d->line_height / 2 + WIN_H / 2;
	if (d->draw_start < 0)
		d->draw_start = 0;
	if (d->draw_end >= WIN_H)
		d->draw_end = WIN_H - 1;
	if (ray->side == 0)
		d->wall_x = game->player.y + ray->perp_wall_dist * ray->ray_dir_y;
	else
		d->wall_x = game->player.x + ray->perp_wall_dist * ray->ray_dir_x;
	d->wall_x -= floor(d->wall_x);
	d->tex_x = calc_tex_x(ray, d->wall_x);
	if (ray->side == 0)
		d->tex_idx = 2;
	else
		d->tex_idx = 0;
	if (ray->side == 0 && ray->ray_dir_x > 0)
		d->tex_idx = 3;
	if (ray->side == 1 && ray->ray_dir_y > 0)
		d->tex_idx = 1;
	d->step = (double)TEX_SIZE / d->line_height;
	d->tex_pos = (d->draw_start - WIN_H / 2.0 + d->line_height / 2.0)
		* d->step;
}

/*
** Draw wall pixels for this column by sampling texture vertically
** from draw_start to draw_end.
*/
static void	draw_textured_column(t_game *game, t_ray *ray, int x)
{
	t_draw_data	d;

	setup_draw_data(game, ray, &d);
	d.y = d.draw_start;
	while (d.y <= d.draw_end)
	{
		put_pixel(&game->img, x, d.y,
			get_pixel_color(game->textures + d.tex_idx,
				d.tex_x, ((int)d.tex_pos % TEX_SIZE)));
		d.tex_pos += d.step;
		d.y++;
	}
}

/*
** Final slice draw entry:
** compute perpendicular wall distance, guard against zero,
** then draw background and textured wall.
*/
void	draw_wall_slice(t_game *game, t_ray *ray, int x)
{
	if (ray->side == 0)
		ray->perp_wall_dist = ray->side_dist_x - ray->delta_dist_x;
	else
		ray->perp_wall_dist = ray->side_dist_y - ray->delta_dist_y;
	if (ray->perp_wall_dist <= 0.0001)
		ray->perp_wall_dist = 0.0001;
	draw_column_ceiling_floor(game, x,
		(int)(WIN_H / 2 - (int)(WIN_H / ray->perp_wall_dist) / 2));
	draw_textured_column(game, ray, x);
}
