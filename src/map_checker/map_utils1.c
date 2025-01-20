/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils1.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hadubois <hadubois@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/18 15:03:09 by hadubois          #+#    #+#             */
/*   Updated: 2025/01/20 12:15:37 by hadubois         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/so_long.h"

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
		if (!map->map)
			return (0);
		free(bigline);
	}
	return (1);
}
