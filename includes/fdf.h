/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fdf.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosantos <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 11:37:15 by mosantos          #+#    #+#             */
/*   Updated: 2025/10/08 12:10:36 by mosantos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#ifndef FDF_H
# define FDF_H
# include "./libft/libft.h"
# include "../minilibx-linux/mlx.h"
# include <X11/keysym.h>
# include <X11/X.h>
# include <X11/Xlib.h>
# include <math.h>

# define WIN_WIDTH 1920
# define WIN_HEIGHT 1080

typedef struct s_point
{
	int	x;
	int	y;
	int	z;
	int	color;
}	t_point;

typedef struct s_map
{
	t_point	**data;
	double	zoom;
	int		offset_x;
	int		offset_y;
	int		projection;
	int		height;
	int		width;
	int		z_min;
	int		z_max;
}	t_map;

typedef struct s_mlx
{
	void	*mlx;
	void	*win;
}	t_mlx;

typedef struct s_img
{
	void	*img;
	char	*addr;
	int		bits_per_pixel;
	int		line_length;
	int		endian;
}	t_img;

typedef struct s_fdf
{
	t_map	map;
	t_img	img;
	t_mlx	mlx;
}	t_fdf;

typedef struct s_linha
{
	t_point	s;
	int		dx;
	int		dy;
	int		err;
}	t_linha;

void	free_matrix(void **arr);
void	ft_error_map(void **arr, void *file);
void	check_extension(char *argv);
void	free_map(t_map *map);
void	ft_dirty_work(t_map *map, char *file);
void	ft_set_zminmax(t_map *map);
void	ft_init_all(t_fdf *fdf, char *file);
void	ft_draw_map(t_fdf *fdf);
void	my_put_pixel_to_image(t_img *img, int x, int y, int color);
int		ft_iscolor(char *str);
int		ft_abs(int n);
int		ft_malloc_map(t_map *map, int fd);
int		ft_key_hook(int keycode, t_fdf *fdf);
int		ft_close_window(t_fdf *fdf);
double	ft_min(double a, double b);
t_point	ft_project_isometric(t_point p, t_map *map);

#endif
