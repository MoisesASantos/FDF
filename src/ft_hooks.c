/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_hooks.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosantos <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 17:44:01 by mosantos          #+#    #+#             */
/*   Updated: 2025/10/08 11:34:18 by mosantos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fdf.h"

int	ft_close_window(t_fdf *fdf)
{
	if (fdf->img.img)
		mlx_destroy_image(fdf->mlx.mlx, fdf->img.img);
	if (fdf->mlx.win)
		mlx_destroy_window(fdf->mlx.mlx, fdf->mlx.win);
	if (fdf->mlx.mlx)
	{
		mlx_destroy_display(fdf->mlx.mlx);
		free(fdf->mlx.mlx);
	}
	free_map(&fdf->map);
	exit(0);
	return (0);
}

int	ft_key_hook(int keycode, t_fdf *fdf)
{
	if (keycode == XK_Escape)
		ft_close_window(fdf);
	return (0);
}
