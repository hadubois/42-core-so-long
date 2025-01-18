/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_map_ok.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hadubois <hadubois@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/17 20:36:55 by hadubois          #+#    #+#             */
/*   Updated: 2025/01/17 21:02:24 by hadubois         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

int	is_valable(int c)
{
	if (c > 32 && c < 127)
		return (1);
	return (0);
}

int	is_ber_file(char *s)
{
	size_t	len;

	len = ft_strlen(s) - 1;
	while (s[len] == ' ' || s[len] == '\t')
		len--;
	if (len > 1 && s[len] == 'r')
	{
		len--;
		if (len > 1 && s[len] == 'e')
		{
			len--;
			if (len > 1 && s[len] == 'b')
			{
				len--;
				if (len > 1 && s[len] == '.')
				{
					len--;
					if (len > 1 && is_valable(s[len]))
						return (1);
				}
			}
		}
	}
	return (0);
}

int	open_file(char *file, t_map *map)
{
	int	fd;

	fd = open(file, O_RDONLY);
	if (fd < 0)
		return (ft_printf("Error\n(can't open file\n"), 0);
	map->fd = fd;
	return (1);
}

void	print_map(char **map)
{
	int	i;

	i = 0;
	while (map[i])
	{
		ft_printf("%s", map[i]);
		++i;
	}
	ft_printf("\n");
}

//rendre solide
int	fill_map(t_map *map)
{
	char	*line;
	char	*temp;
	char	*bigline;

	bigline = NULL;
	line = get_next_line(map->fd);
	while (line != NULL)
	{
		temp = bigline;
		bigline = ft_strjoin(temp, line);
		free(temp);
		free(line);
		temp = bigline;
		bigline = ft_strjoin(bigline, "^");
		free(temp);
		line = get_next_line(map->fd);
	}
	if (bigline)
	{
		map->map = ft_split(bigline, '^');
		free(bigline);
	}
	return (1);
}

int	is_rectangle(t_map *map)
{
	int	i;

	i = 0;
	map->width = ft_strlen(map->map[i]);
	while (map->map[i])
	{
		if (ft_strlen(map->map[i]) != map->width)
			return (ft_printf("not rectangle\n"), 0);
		++i;
	}
	return (1);
}

void	set_player_pos(t_map *map, int x, int y)
{
	map->player_x = x;
	map->player_y = y;
}

int	handle_items_pos(t_map *map)
{
	int	i;
	int	j;

	i = 0;
	while (map->map[i])
	{
		j = 0;
		while (map->map[i][j])
		{
			if (map->map[i][j] == 'C')
				map->c++;
			if (map->map[i][j] == 'E')
				map->e++;
			if (map->map[i][j] == 'P')
			{
				map->p++;
				set_player_pos(map, i, j);
			}
			j++;
		}
		++i;
	}
	if (map->c < 1 || map->p != 1 || map->e != 1)
		return (printf("couille dans le pate\n"), 0);
	return (1);
}

void	set_nb_lines(t_map *map)
{
	size_t	i;

	i = 0;
	while (map->map[i])
		i++;
	map->height = i;
}

int	is_horizontal_wall(char *s)
{
	size_t	i;
	size_t	len;

	len = ft_strlen(s);
	i = 0;
	while (s[i] && i < len - 1)
	{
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
	i = 0;
	while (i < nb_lines)
	{
		if ((i == 0 || i == nb_lines - 1) && !is_horizontal_wall(map->map[i]))
			return (0);
		else
		{
			if (map->map[i][0] != '1' || map->map[i][map->width - 2] != '1')
				return (0);
		}
		++i;
	}
	return (1);
}

int	is_map_ok(char *s, t_map *map)
{
	char	**map_cpy;

	if (!open_file(s, map))
		return (0);
	if (!fill_map(map))
		return (0);
	if (!map->map)
		return (0);
	print_map(map->map);
	if (!is_rectangle(map))
		return (0);
	if (!handle_items_pos(map))
		return (0);
	set_nb_lines(map);
	if (!is_outline(map))
		return (ft_printf("Outline K.O\n"), 0);
	map_cpy = copy_map(map);
	explore(map_cpy, map->player_x, map->player_y);
	if (!is_possible(map_cpy))
		return (printf("kapout\n"), 0);
	ft_printf("Map O.K :)\n");
	free_split_elt(map_cpy);
	return (1);
}
