/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_key.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hadubois <hadubois@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/20 10:40:20 by hadubois          #+#    #+#             */
/*   Updated: 2025/01/20 10:44:14 by hadubois         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/so_long.h"

int	exit_game(t_params *params)
{
	cleanup(params);
	exit(ft_printf("FIN_X\n"));
	return (1);
}

void	move_player(t_params *params, int new_x, int new_y)
{
	if (params->map->map[new_y][new_x] == '1')
		return ;
	if (params->map->map[new_y][new_x] == 'C')
	{
		params->map->c--;
		params->map->map[new_y][new_x] = '0';
	}
	if (params->map->map[new_y][new_x] == 'E')
	{
		if (params->map->c == 0)
		{
			cleanup(params);
			exit(ft_printf("a bientot...\n"));
		}
		return ;
	}
	params->map->map[params->map->player_y][params->map->player_x] = '0';
	params->map->player_x = new_x;
	params->map->player_y = new_y;
	params->map->map[new_y][new_x] = 'P';
	ft_printf("nb of moves [%d]\n", params->moves++ + 1);
	mlx_clear_window(params->mlx, params->win);
	draw_map(params);
}

int	handle_key(int keycode, t_params *params)
{
	if (keycode == 65307)
		exit(ft_printf("END_GAME\n"));
	if (keycode == 119)
		move_player(params, params->map->player_x, params->map->player_y - 1);
	if (keycode == 97)
		move_player(params, params->map->player_x - 1, params->map->player_y);
	if (keycode == 115)
		move_player(params, params->map->player_x, params->map->player_y + 1);
	if (keycode == 100)
		move_player(params, params->map->player_x + 1, params->map->player_y);
	return (1);
}
