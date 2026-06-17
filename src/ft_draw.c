/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_draw.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosantos <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/23 13:52:19 by mosantos          #+#    #+#             */
/*   Updated: 2025/10/08 11:55:19 by mosantos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fdf.h"

t_point	ft_project_isometric(t_point p, t_map *map)
{
	double	prev_x;
	double	prev_y;

	p.x *= map->zoom / 2;
	p.y *= map->zoom / 2;
	p.z *= map->zoom / 2;
	prev_x = p.x;
	prev_y = p.y;
	p.x = (prev_x - prev_y) * cos(0.523599);
	p.y = (prev_x + prev_y) * sin(0.523599) - p.z;
	p.x += map->offset_x;
	p.y += map->offset_y;
	return (p);
}

static void	ft_move_point(t_point *a, t_linha *linha)
{
	int	e2;

	e2 = 2 * (linha->err);
	if (e2 > -linha->dy)
	{
		linha->err -= linha->dy;
		a->x += linha->s.x;
	}
	if (e2 < linha->dx)
	{
		linha->err += linha->dx;
		a->y += linha->s.y;
	}
}

void	ft_draw_line(t_point a, t_point b, t_img *img)
{
	t_linha	linha;

	linha.dx = ft_abs(b.x - a.x);
	linha.dy = ft_abs(b.y - a.y);
	if (a.x < b.x)
		linha.s.x = 1;
	else
		linha.s.x = -1;
	if (a.y < b.y)
		linha.s.y = 1;
	else
		linha.s.y = -1;
	linha.err = linha.dx - linha.dy;
	while (1)
	{
		my_put_pixel_to_image(img, a.x, a.y, a.color);
		if (a.x == b.x && a.y == b.y)
			break ;
		ft_move_point(&a, &linha);
	}
}

static void	ft_draw_lines_adj(t_fdf *fdf, int x, int y, t_point p1)
{
	t_point	p2;

	if (x < fdf->map.width - 1)
	{
		p2 = ft_project_isometric(fdf->map.data[y][x + 1], &fdf->map);
		ft_draw_line(p1, p2, &fdf->img);
	}
	if (y < fdf->map.height - 1)
	{
		p2 = ft_project_isometric(fdf->map.data[y + 1][x], &fdf->map);
		ft_draw_line(p1, p2, &fdf->img);
	}
}

void	ft_draw_map(t_fdf *fdf)
{
	int		y;
	int		x;
	t_point	p1;

	y = 0;
	while (y < fdf->map.height)
	{
		x = 0;
		while (x < fdf->map.width)
		{
			p1 = ft_project_isometric(fdf->map.data[y][x], &fdf->map);
			ft_draw_lines_adj(fdf, x, y, p1);
			x++;
		}
		y++;
	}
	mlx_put_image_to_window(fdf->mlx.mlx, fdf->mlx.win, fdf->img.img, 0, 0);
}
