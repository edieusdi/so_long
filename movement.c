/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebin-ahm <ebin-ahm@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/18 17:20:27 by ebin-ahm          #+#    #+#             */
/*   Updated: 2026/05/08 16:45:44 by ebin-ahm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	free_map(t_game *game)
{
	int	i;

	i = 0;
	while (game->map[i])
		free(game->map[i++]);
	free(game->map);
}

static void	collect_item(t_game *game, int x, int y)
{
	if (game->map[y][x] == 'C')
		game->collectibles--;
	if (game->map[y][x] == 'E' && game->collectibles == 0)
	{
		ft_putstr_fd("You win!\n", 1);
		free_map(game);
		mlx_destroy_window(game->mlx, game->win);
		mlx_destroy_display(game->mlx);
		free(game->mlx);
		exit(0);
	}
}

static void	update_map(t_game *game, int new_x, int new_y)
{
	game->map[game->player_y][game->player_x] = game->under_player;
	if (game->map[new_y][new_x] == 'C')
		game->under_player = '0';
	else
		game->under_player = game->map[new_y][new_x];
	game->map[new_y][new_x] = 'P';
	game->player_x = new_x;
	game->player_y = new_y;
}

static void	print_moves(t_game *game)
{
	char	*moves_str;

	moves_str = ft_itoa(game->moves);
	ft_putstr_fd("Moves: ", 1);
	ft_putstr_fd(moves_str, 1);
	ft_putstr_fd("\n", 1);
	free(moves_str);
}

void	move_player(t_game *game, int dx, int dy)
{
	int	new_x;
	int	new_y;

	new_x = game->player_x + dx;
	new_y = game->player_y + dy;
	if (game->map[new_y][new_x] == '1')
		return ;
	collect_item(game, new_x, new_y);
	update_map(game, new_x, new_y);
	game->moves++;
	print_moves(game);
	render_map(game);
}
