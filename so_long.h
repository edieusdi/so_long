/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebin-ahm <ebin-ahm@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/18 16:28:19 by ebin-ahm          #+#    #+#             */
/*   Updated: 2026/05/08 16:45:42 by ebin-ahm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include "mlx.h"
# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>

# define BUFFER_SIZE 42

# define TILE_SIZE 64

typedef struct s_img
{
	void	*img;
	int		width;
	int		height;
}	t_img;

/* ---- STRUCTURES ---- */

typedef struct s_game
{
	void	*mlx;
	void	*win;
	char	**map;
	int		map_width;
	int		map_height;
	int		player_x;
	int		player_y;
	int		collectibles;
	int		moves;
	char	under_player;
	t_img	wall;
	t_img	floor;
	t_img	player;
	t_img	collect;
	t_img	exit;
}	t_game;

/* ---- MAP ---- */
void	parse_map(t_game *game, char *filename);

/* ---- UTILS ---- */
int		ft_strlen(char *str);
char	*ft_strdup(char *str);
char	**ft_split(char *str, char c);
int		ft_strncmp(char *s1, char *s2, int n);
void	ft_putstr_fd(char *str, int fd);
char	*ft_itoa(int n);
char	*ft_strjoin(char *s1, char *s2);
char	*get_next_line(int fd);
void	*ft_memcpy(void *dst, void *src, int n);
void	*ft_memset(void *ptr, int value, int size);
void	count_elements(char *row, int *p, int *e, int *c);
/* ---- VALIDATION ---- */
void	validate_map(t_game *game);
void	flood_fill(t_game *game);
/* ---- RENDER ---- */
void	load_textures(t_game *game);
void	render_map(t_game *game);
/* ---- INIT ---- */
void	init_window(t_game *game);
/* ---- MOVEMENT ---- */
void	move_player(t_game *game, int dx, int dy);

#endif
