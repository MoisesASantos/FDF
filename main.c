/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_parsing2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosantos <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 11:27:46 by mosantos          #+#    #+#             */
/*   Updated: 2025/09/19 11:27:52 by mosantos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./includes/fdf.h"
#include "./minilibx-linux/mlx.h"

int	main(int argc, char **argv)
{
	t_fdf	fdf;

	if (argc != 2)
	{
		ft_printf("Uso: ./fdf <map_file>\n");
		return (1);
	}
	ft_init_all(&fdf, argv[1]);
	ft_draw_map(&fdf);
	mlx_hook(fdf.mlx.win, KeyPress, KeyPressMask, ft_key_hook, &fdf);
	mlx_hook(fdf.mlx.win, 17, 0, ft_close_window, &fdf);
	mlx_loop(fdf.mlx.mlx);
	return (0);
}
