/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_error.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosantos <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 11:26:21 by mosantos          #+#    #+#             */
/*   Updated: 2025/10/08 11:33:54 by mosantos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fdf.h"

void	ft_set_zminmax(t_map *map)
{
	int	y;
	int	x;
	int	z;

	map->z_min = map->data[0][0].z;
	map->z_max = map->data[0][0].z;
	y = 0;
	while (y < map->height)
	{
		x = 0;
		while (x < map->width)
		{
			z = map->data[y][x].z;
			if (z < map->z_min)
				map->z_min = z;
			if (z > map->z_max)
				map->z_max = z;
			x++;
		}
		y++;
	}
}

void	free_matrix(void **arr)
{
	int	i;

	i = 0;
	if (!arr)
		return ;
	while (arr[i])
	{
		free(arr[i]);
		i++;
	}
	free(arr);
}

void	ft_error_map(void **arr, void *file)
{
	if (arr)
		free_matrix(arr);
	if (file)
		free(file);
	ft_putendl_fd("INVALID MAP", 2);
	exit(1);
}

void	check_extension(char *argv)
{
	int	len;

	len = ft_strlen(argv);
	if (len < 4 || (ft_strncmp(argv + len - 4, ".fdf", 4) != 0))
	{
		ft_putendl_fd("INVALID MAP", 2);
		exit(1);
	}
}

void	free_map(t_map *map)
{
	int	i;

	if (!map || !map->data)
		return ;
	i = 0;
	while (i < map->height)
	{
		if (map->data[i])
			free(map->data[i]);
		i++;
	}
	free(map->data);
	map->data = NULL;
}
