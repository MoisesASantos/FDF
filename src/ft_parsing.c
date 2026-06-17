/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_parsing.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosantos <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 11:26:52 by mosantos          #+#    #+#             */
/*   Updated: 2025/10/08 11:38:38 by mosantos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fdf.h"

int	ft_handle_value(char **split, t_map *map, int x, int y)
{
	char	**split_value;
	int		error;

	error = 0;
	split_value = ft_split(split[x], ',');
	if (!split_value)
		return (1);
	map->data[y][x].z = ft_atoll(split_value[0], &error);
	if (split_value[1] && ft_iscolor(split_value[1]))
		map->data[y][x].color = ft_atoll_base(split_value[1], 16, &error);
	else
		map->data[y][x].color = 0xFF0000;
	map->data[y][x].x = x;
	map->data[y][x].y = y;
	free_matrix((void **)split_value);
	return (error);
}

static char	**ft_read_and_split_line(t_map *map, int fd, int y)
{
	char	*line;
	char	*buffer;
	char	**split;

	line = get_next_line(fd);
	if (!line)
	{
		if (y < map->height)
			ft_error_map((void **)map->data, NULL);
		return (NULL);
	}
	buffer = ft_strtrim(line, "\n");
	free(line);
	if (!buffer)
		ft_error_map((void **)map->data, NULL);
	split = ft_split(buffer, ' ');
	free(buffer);
	if (!split)
		ft_error_map((void **)map->data, NULL);
	return (split);
}

static void	ft_fill_row(t_map *map, char **split, int y)
{
	int	x;

	x = 0;
	while (x < map->width)
	{
		if (ft_handle_value(split, map, x, y))
			ft_error_map((void **)map->data, (void *)split);
		x++;
	}
	free_matrix((void **)split);
}

void	ft_put_value(t_map *map, int fd)
{
	char	**split;
	int		y;

	y = 0;
	while (y < map->height)
	{
		split = ft_read_and_split_line(map, fd, y);
		if (!split)
			return ;
		ft_fill_row(map, split, y);
		y++;
	}
	ft_set_zminmax(map);
	if (map->z_max == 0 && map->z_min == 0)
	{
		map->z_max = 3;
		map->z_min = -3;
	}
}

void	ft_dirty_work(t_map *map, char *file)
{
	int	fd;

	fd = open(file, O_RDONLY);
	if (fd < 0)
		ft_error_map(NULL, NULL);
	ft_malloc_map(map, fd);
	close(fd);
	fd = open(file, O_RDONLY);
	if (fd < 0)
		ft_error_map((void **)map->data, NULL);
	ft_put_value(map, fd);
	close(fd);
}
