/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hadubois <hadubois@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/16 14:27:32 by hadubois          #+#    #+#             */
/*   Updated: 2025/01/18 15:20:36 by hadubois         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

int	main(int ac, char *av[])
{
	t_map	*map;

	ft_printf("------------------------------------------\n");
	map = malloc(sizeof(t_map));
	map->p = 0;
	map->c = 0;
	map->e = 0;
	if (!map)
		return (EXIT_FAILURE);
	if (ac != 2)
		return (free_map(map), ft_printf("Error\n(nb args)\n"), EXIT_FAILURE);
	if (!is_ber_file(av[1]))
		return (free_map(map), ft_printf("Error\n(file name)\n"), EXIT_FAILURE);
	if (!is_map_ok(av[1], map))
		return (free_map(map), ft_printf("Error\n(map)\n"), EXIT_FAILURE);
	free_map(map);
	ft_printf("------------------------------------------\n");
	return (EXIT_SUCCESS);
}
