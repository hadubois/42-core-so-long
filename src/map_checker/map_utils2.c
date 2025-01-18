/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hadubois <hadubois@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/18 15:09:51 by hadubois          #+#    #+#             */
/*   Updated: 2025/01/18 15:20:50 by hadubois         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/so_long.h"

void	set_player_pos(t_map *map, int x, int y)
{
	map->player_x = x;
	map->player_y = y;
}

void	set_nb_lines(t_map *map)
{
	size_t	i;

	i = 0;
	while (map->map[i])
		i++;
	map->height = i;
}
