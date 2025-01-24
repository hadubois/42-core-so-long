/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_map_ok.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hadubois <hadubois@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/17 20:36:55 by hadubois          #+#    #+#             */
/*   Updated: 2025/01/24 14:02:18 by hadubois         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/so_long.h"

size_t	lenwinoeof(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	++i;
	if (str[i - 1] == '\n')
	i--;
	return (i);
}
int	is_rectangle(t_map *map)
{
	int	i;

	i = 0;
	map->width = lenwinoeof(map->map[i]);
	while (map->map[i])
	{
		printf("%d %ld\n", i, lenwinoeof(map->map[i]));
		if (lenwinoeof(map->map[i]) != map->width)
			return (0);
		++i;
	}
	return (1);
}

int	handle_items_pos(t_map *map)
{
	int	i;
	int	j;

	i = 0;
	while (map->map[i])
	{
		j = 0;
		while (map->map[i][j] && map->map[i][j] != '\n')
		{
			printf("x%d, y%d : %c\n", i, j, map->map[i][j]);
			if (map->map[i][j] == 'C')
				map->c++;
			else if (map->map[i][j] == 'E')
				map->e++;
			else if (map->map[i][j] == 'P')
			{
				map->p++;
				set_player_pos(map, j, i);
			}
			else if (map->map[i][j] == '0' || map->map[i][j] == '1')
			{
				j++;
				continue ;
			}
			else
				return (perror("charactere non reconnu\n"), 0);
			j++;
		}
		++i;
	}
	if (map->c < 1 || map->p != 1 || map->e != 1)
		return (0);
	return (1);
}

int	is_horizontal_wall(char *s)
{
	size_t	i;
	size_t	len;

	len = lenwinoeof(s);
	i = 0;
	while (s[i] && i < len)
	{
		printf("%c ", s[i]);
		if (s[i] != '1')
			return (0);
		++i;
	}
	return (1);
}

int	is_outline(t_map *map)
{
	size_t	i;
	size_t	nb_lines;

	nb_lines = map->height;
	printf("nb of lines %ld\n", nb_lines);
	i = 0;
	while (i < nb_lines)
	{
		if ((i == 0 || i == nb_lines - 1) && !is_horizontal_wall(map->map[i]))
			return (perror("up or down line\n"), 0);
		else
		{
			if (map->map[i][0] != '1' || map->map[i][map->width - 1] != '1')
				return (perror("side\n"), 0);
		}
		++i;
	}
	return (1);
}

int	is_map_ok(char *s, t_map *map)
{
	char	**map_cpy;

	if (!open_file(s, map))
		return (perror("openning file\n"), 0);
	if (!fill_map(map))
		return (close(map->fd), 0);
	close (map->fd);
	if (!map->map)
		return (0);
	if (!is_rectangle(map))
		return (perror("not rectangle\n"), 0);
	if (!handle_items_pos(map))
		return (perror("items K.O\n"), 0);
	set_nb_lines(map);
	if (!is_outline(map))
		return (perror("outline k.o\n"), 0);
	map_cpy = copy_map(map);
	if (!map_cpy)
		return (perror("fail map_cpy\n"), 0);
	explore(map_cpy, map->player_x, map->player_y);
	if (!is_possible(map_cpy))
		return (free_split_elt(map_cpy), 0);
	free_split_elt(map_cpy);
	return (1);
}
