/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_all.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hadubois <hadubois@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/17 21:07:51 by hadubois          #+#    #+#             */
/*   Updated: 2025/01/17 21:07:58 by hadubois         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/so_long.h"

void	free_map(t_map *map)
{
	int	i;

	i = 0;
	if (map->map)
	{
		while (map->map[i])
		{
			free(map->map[i]);
			++i;
		}
		free(map->map);
	}
	if (map)
		free(map);
}

void	free_split_elt(char **a)
{
	int	i;

	i = 0;
	while (a[i])
	{
		free(a[i]);
		++i;
	}
	free(a);
}
