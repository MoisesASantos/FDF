/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_initial.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosantos <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 11:34:16 by mosantos          #+#    #+#             */
/*   Updated: 2025/10/08 11:39:04 by mosantos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fdf.h"

void	my_put_pixel_to_image(t_img *img, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || y < 0 || x >= WIN_WIDTH || y >= WIN_HEIGHT)
		return ;
	dst = img->addr + (y * img->line_length + x * (img->bits_per_pixel / 8));
	*(unsigned int *)dst = color;
}

static void	ft_initial_zoom(t_map *map)
{
	int		scale_x;
	int		scale_y;
	double	depth_factor;

	scale_x = WIN_WIDTH / (map->width * 2.0);
	scale_y = WIN_HEIGHT / (map->height * 2.0);
	if (scale_x < scale_y)
		map->zoom = scale_x;
	else
		map->zoom = scale_y;
	if (map->zoom < 1)
		map->zoom = 1;
	depth_factor = map->z_max - map->z_min;
	if (depth_factor < 1)
		depth_factor = 1;
	map->zoom = map->zoom / (depth_factor * 0.15);
	if (map->zoom < 2)
		map->zoom = 2;
	if (map->zoom > 80)
		map->zoom = 80;
	map->offset_x = (WIN_WIDTH / 2) - ((map->width - map->height)
			* map->zoom * cos(0.523599)) / 2;
	map->offset_y = (WIN_HEIGHT / 2) - ((map->width + map->height)
			* map->zoom * sin(0.523599)) / 2;
}

void	ft_init_all(t_fdf *fdf, char *file)
{
	ft_dirty_work(&fdf->map, file);
	ft_initial_zoom(&fdf->map);
	fdf->mlx.mlx = mlx_init();
	if (!fdf->mlx.mlx)
	{
		free_map(&fdf->map);
		exit(1);
	}
	fdf->mlx.win = mlx_new_window(fdf->mlx.mlx, WIN_WIDTH, WIN_HEIGHT, "FDF");
	fdf->img.img = mlx_new_image(fdf->mlx.mlx, WIN_WIDTH, WIN_HEIGHT);
	fdf->img.addr = mlx_get_data_addr(fdf->img.img, &fdf->img.bits_per_pixel,
			&fdf->img.line_length, &fdf->img.endian);
}
