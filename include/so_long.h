/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hadubois <hadubois@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/16 14:28:34 by hadubois          #+#    #+#             */
/*   Updated: 2025/01/18 15:16:12 by hadubois         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include <stdlib.h>
# include <unistd.h>
# include <stdio.h>
# include <fcntl.h>
# include "mlx.h"
# include "libft.h"
# include "get_next_line.h"
# include "ft_printf.h"

typedef struct s_map
{
	char	**map;
	size_t	width;
	size_t	height;
	int		player_x;
	int		player_y;
	int		fd;
	int		c;
	int		e;
	int		p;
}	t_map;

int		is_ber_file(char *s);
int		is_possible(char **map);
int		is_map_ok(char *s, t_map *map);
char	**copy_map(t_map *map);
void	free_map(t_map *map);
void	free_split_elt(char **a);
void	explore(char **map, int x, int y);
//map_utils1.c
void	print_map(char **map);
int		fill_map(t_map *map);
int		open_file(char *file, t_map *map);
int		is_ber_file(char *s);
//map_utils2.c
void	set_player_pos(t_map *map, int x, int y);
void	set_nb_lines(t_map *map);
//graphics
int		init_window(void);
#endif
