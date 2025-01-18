/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hadubois <hadubois@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/18 15:12:27 by hadubois          #+#    #+#             */
/*   Updated: 2025/01/18 15:19:42 by hadubois         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/so_long.h"

struct	s_data
{
	void	*mlx_ptr;
	void	*win_ptr;
	void	*img_ptr;
	int		width;
	int		height;
	int		x;
	int		y;
};

void cleanup(struct s_data *data) {
	if (data->img_ptr)
		mlx_destroy_image(data->mlx_ptr, data->img_ptr);
	if (data->win_ptr)
		mlx_destroy_window(data->mlx_ptr, data->win_ptr);
	if (data->mlx_ptr) {
		mlx_destroy_display(data->mlx_ptr);
		free(data->mlx_ptr);
		if (data)
			free(data);
	}
}

int	echap(int keycode, struct s_data *data)
{
	// Fonction de gestion du clavier
	if (keycode == 65307)
	{
		cleanup(data);
		exit(printf("Fin du programme\n"));
	}
	if (keycode == 65361) // Flèche gauche
	{
		printf("gauche\n");
		data->x -= 10;
	}
	if (keycode == 65362) // Flèche haut
	{
		printf("haut\n");
		data->y -= 10;
	}
	if (keycode == 65363) // Flèche droite
	{
		printf("droite\n");
		data->x += 10;
	}
	if (keycode == 65364) // Flèche bas
	{
		printf("bas\n");
		data->y += 10;
	}
	mlx_clear_window(data->mlx_ptr, data->win_ptr);

	mlx_destroy_image(data->mlx_ptr, data->img_ptr);
	data->img_ptr = mlx_xpm_file_to_image(data->mlx_ptr, "./mario.xpm", &data->width, &data->height);
	mlx_put_image_to_window(data->mlx_ptr, data->win_ptr, data->img_ptr, data->x, data->y);

	return (1);
}

int	init_window(void)
{
	struct s_data	*data;

	data = malloc(sizeof(struct s_data));
	if (!data)
		return(1);
	data->mlx_ptr = mlx_init();
	data->win_ptr = mlx_new_window(data->mlx_ptr, 800, 600, "Premiere fenetre :)");
	data->x = 0;
	data->y = 0;
	data->width = 512;
	data->height = 512;

	data->img_ptr = mlx_xpm_file_to_image(data->mlx_ptr, "./mario.xpm", &data->width, &data->height);
	mlx_put_image_to_window(data->mlx_ptr, data->win_ptr, data->img_ptr, data->x, data->y);

	mlx_hook(data->win_ptr, 2, 1L << 0, echap, data);

	mlx_loop(data->mlx_ptr);
	cleanup(data);
	return (1);
}

/**
  for (data->x = 390; data->x <= 410; data->x++)
  for (data->y = 290; data->y <= 310; data->y++)
  mlx_pixel_put(data->mlx_ptr, data->win_ptr, data->x, data->y, 0x0000ff);

*/
