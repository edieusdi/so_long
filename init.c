/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebin-ahm <ebin-ahm@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/18 17:16:04 by ebin-ahm          #+#    #+#             */
/*   Updated: 2026/05/08 16:45:46 by ebin-ahm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	cleanup(t_game *game)
{
	int	i;

	if (game->map)
	{
		i = 0;
		while (game->map[i])
			free(game->map[i++]);
		free(game->map);
	}
	if (game->wall.img)
		mlx_destroy_image(game->mlx, game->wall.img);
	if (game->floor.img)
		mlx_destroy_image(game->mlx, game->floor.img);
	if (game->player.img)
		mlx_destroy_image(game->mlx, game->player.img);
	if (game->collect.img)
		mlx_destroy_image(game->mlx, game->collect.img);
	if (game->exit.img)
		mlx_destroy_image(game->mlx, game->exit.img);
	if (game->win)
		mlx_destroy_window(game->mlx, game->win);
}

static int	handle_close(t_game *game)
{
	cleanup(game);
	mlx_destroy_display(game->mlx);
	free(game->mlx);
	ft_putstr_fd("Goodbye!\n", 1);
	exit(0);
	return (0);
}

static int	handle_keypress(int key, t_game *game)
{
	if (key == 65307)
	{
		cleanup(game);
		mlx_destroy_display(game->mlx);
		free(game->mlx);
		ft_putstr_fd("Goodbye!\n", 1);
		exit(0);
	}
	if (key == 119 || key == 65362)
		move_player(game, 0, -1);
	if (key == 115 || key == 65364)
		move_player(game, 0, 1);
	if (key == 97 || key == 65361)
		move_player(game, -1, 0);
	if (key == 100 || key == 65363)
		move_player(game, 1, 0);
	return (0);
}

void	init_window(t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
	{
		ft_putstr_fd("Error\nMLX init failed\n", 2);
		exit(1);
	}
	game->win = mlx_new_window(game->mlx,
			game->map_width * TILE_SIZE,
			game->map_height * TILE_SIZE,
			"So Long!");
	if (!game->win)
	{
		ft_putstr_fd("Error\nWindow creation failed\n", 2);
		exit(1);
	}
	mlx_key_hook(game->win, handle_keypress, game);
	mlx_hook(game->win, 17, 0, handle_close, game);
}
