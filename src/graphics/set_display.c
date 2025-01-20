/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_display.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hadubois <hadubois@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/18 15:12:27 by hadubois          #+#    #+#             */
/*   Updated: 2025/01/20 11:16:11 by hadubois         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/so_long.h"

void	fill_background(void *img, int width, int height, int color)
{
	char	*pixel;
	int		y;
	int		x;
	char	*addr;
	int		bits_per_pixel;
	int		line_length;
	int		endian;

	addr = mlx_get_data_addr(img, &bits_per_pixel, &line_length, &endian);
	y = 0;
	while (y < height)
	{
		x = 0;
		while (x < width)
		{
			pixel = addr + (y * line_length + x * (bits_per_pixel / 8));
			*(unsigned int *)pixel = color;
			x++;
		}
		y++;
	}
}

int	load_textures(t_params *params)
{
	int	width;
	int	height;

	params->player_img = mlx_xpm_file_to_image(params->mlx,
			"./textures/player.xpm", &width, &height);
	if (!params->player_img)
		return (0);
	params->wall_img = mlx_xpm_file_to_image(params->mlx,
			"./textures/wall.xpm", &width, &height);
	if (!params->wall_img)
		return (0);
	params->collectible_img = mlx_xpm_file_to_image(params->mlx,
			"./textures/collectible.xpm", &width, &height);
	if (!params->collectible_img)
		return (0);
	params->exit_img = mlx_xpm_file_to_image(params->mlx,
			"./textures/exit.xpm", &width, &height);
	if (!params->exit_img)
		return (0);
	return (1);
}

void draw_map(t_params *params)
{
	size_t	x;
	size_t	y;

	mlx_put_image_to_window(params->mlx, params->win, params->bg, 0, 0);
	y = 0;
	while (y < params->map->height)
	{
		x = 0;
		while (x < params->map->width)
		{
			if (params->map->map[y][x] == '1') // Mur
				mlx_put_image_to_window(params->mlx, params->win,
						params->wall_img, x * 64, y * 64);
			else if (params->map->map[y][x] == 'C') // Collectible
				mlx_put_image_to_window(params->mlx, params->win,
						params->collectible_img, x * 64, y * 64);
			else if (params->map->map[y][x] == 'E') // Sortie
				mlx_put_image_to_window(params->mlx, params->win,
						params->exit_img, x * 64, y * 64);
			else if (params->map->map[y][x] == 'P') // Joueur
				mlx_put_image_to_window(params->mlx, params->win,
						params->player_img, x * 64, y * 64);
			x++;
		}
		y++;
	}
}

int	init_window(t_params *params)
{
	params->mlx = mlx_init();
	params->win = mlx_new_window(params->mlx, (params->map->width - 1) * 64,
			params->map->height * 64, "./so_long");
	params->bg = mlx_new_image(params->mlx, (params->map->width - 1) * 64,
			params->map->height * 64);
	fill_background(params->bg, (params->map->width - 1) * 64,
			params->map->height * 64, 0x87CEEB);
	load_textures(params);
	draw_map(params);
	mlx_hook(params->win, 2, 1L << 0, handle_key, params);
	mlx_hook(params->win, 17, 0, exit_game, params);
	mlx_loop(params->mlx);
	cleanup(params);
	return (1);
}
