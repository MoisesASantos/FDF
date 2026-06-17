/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_parsing2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosantos <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 11:26:59 by mosantos          #+#    #+#             */
/*   Updated: 2025/10/08 11:40:07 by mosantos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fdf.h"

static void	ft_init_map(t_map *map)
{
	map->data = NULL;
	map->height = 0;
	map->width = 0;
	map->z_min = 0;
	map->z_max = 0;
	map->zoom = 1.0;
	map->offset_x = 0;
	map->offset_y = 0;
	map->projection = 0;
}

int	ft_iscolor(char *str)
{
	int	i;

	if (!str || !(str[0] == '0' && (str[1] == 'x' || str[1] == 'X')))
		return (0);
	i = 2;
	if (!str[i])
		return (0);
	while (str[i])
	{
		if (!ft_isdigit(str[i]) && !(str[i] >= 'a' && str[i] <= 'f')
			&& !(str[i] >= 'A' && str[i] <= 'F'))
			return (0);
		i++;
	}
	return (1);
}

static int	ft_get_cols(char *line)
{
	char	**split;
	char	*buffer;
	int		count;

	buffer = ft_strtrim(line, "\n");
	free(line);
	if (!buffer)
		ft_error_map(NULL, NULL);
	split = ft_split(buffer, ' ');
	free(buffer);
	if (!split)
		ft_error_map(NULL, NULL);
	count = 0;
	while (split[count])
		count++;
	if (count == 0)
		ft_error_map((void **)split, NULL);
	free_matrix((void **)split);
	return (count);
}

static void	ft_get_lengthmap(int fd, t_map *map)
{
	char	*line;
	int		width;

	line = get_next_line(fd);
	if (!line)
		ft_error_map(NULL, NULL);
	map->width = ft_get_cols(line);
	if (map->width <= 0)
		ft_error_map(NULL, NULL);
	map->height = 1;
	while (1)
	{
		line = get_next_line(fd);
		if (!line)
			return ;
		width = ft_get_cols(line);
		if (width != map->width)
			ft_error_map(NULL, NULL);
		map->height++;
	}
}

int	ft_malloc_map(t_map *map, int fd)
{
	int	i;

	ft_init_map(map);
	ft_get_lengthmap(fd, map);
	if (map->width <= 0 || map->height <= 0)
		ft_error_map(NULL, NULL);
	map->data = ft_calloc(map->height, sizeof(t_fdf *));
	if (!map->data)
		ft_error_map(NULL, NULL);
	i = 0;
	while (i < map->height)
	{
		map->data[i] = ft_calloc(map->width, sizeof(t_fdf));
		if (!map->data[i])
			ft_error_map((void **)map->data, NULL);
		i++;
	}
	return (1);
}
