/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebin-ahm <ebin-ahm@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/18 17:15:26 by ebin-ahm          #+#    #+#             */
/*   Updated: 2026/05/07 21:46:49 by ebin-ahm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	load_img(t_game *game, t_img *img, char *path)
{
	img->img = mlx_xpm_file_to_image(game->mlx, path,
			&img->width, &img->height);
	if (!img->img)
	{
		ft_putstr_fd("Error\nFailed to load texture: ", 2);
		ft_putstr_fd(path, 2);
		ft_putstr_fd("\n", 2);
		exit(1);
	}
}

void	load_textures(t_game *game)
{
	load_img(game, &game->wall, "textures/wall.xpm");
	load_img(game, &game->floor, "textures/floor.xpm");
	load_img(game, &game->player, "textures/player.xpm");
	load_img(game, &game->collect, "textures/collectible.xpm");
	load_img(game, &game->exit, "textures/exit.xpm");
}

static void	draw_tile(t_game *game, t_img *img, int x, int y)
{
	mlx_put_image_to_window(game->mlx, game->win,
		img->img, x * TILE_SIZE, y * TILE_SIZE);
}

static t_img	*get_tile_img(t_game *game, char tile)
{
	if (tile == '1')
		return (&game->wall);
	if (tile == 'P')
		return (&game->player);
	if (tile == 'C')
		return (&game->collect);
	if (tile == 'E')
		return (&game->exit);
	return (&game->floor);
}

void	render_map(t_game *game)
{
	int	y;
	int	x;

	y = 0;
	while (y < game->map_height)
	{
		x = 0;
		while (x < game->map_width)
		{
			draw_tile(game, get_tile_img(game, game->map[y][x]), x, y);
			x++;
		}
		y++;
	}
}
