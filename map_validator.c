/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validator.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebin-ahm <ebin-ahm@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/18 17:04:56 by ebin-ahm          #+#    #+#             */
/*   Updated: 2026/05/07 21:46:47 by ebin-ahm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	check_chars(t_game *game)
{
	int	y;
	int	x;

	y = 0;
	while (y < game->map_height)
	{
		x = 0;
		while (x < game->map_width)
		{
			if (game->map[y][x] != '0' && game->map[y][x] != '1'
				&& game->map[y][x] != 'C' && game->map[y][x] != 'E'
				&& game->map[y][x] != 'P')
				return (0);
			x++;
		}
		y++;
	}
	return (1);
}

static int	check_rectangular(t_game *game)
{
	int	y;

	y = 0;
	while (y < game->map_height)
	{
		if (ft_strlen(game->map[y]) != game->map_width)
			return (0);
		y++;
	}
	return (1);
}

static int	check_walls(t_game *game)
{
	int	i;

	i = 0;
	while (i < game->map_width)
	{
		if (game->map[0][i] != '1'
			|| game->map[game->map_height - 1][i] != '1')
			return (0);
		i++;
	}
	i = 0;
	while (i < game->map_height)
	{
		if (game->map[i][0] != '1'
			|| game->map[i][game->map_width - 1] != '1')
			return (0);
		i++;
	}
	return (1);
}

static int	check_elements(t_game *game)
{
	int	y;
	int	p;
	int	e;
	int	c;

	y = 0;
	p = 0;
	e = 0;
	c = 0;
	while (y < game->map_height)
		count_elements(game->map[y++], &p, &e, &c);
	game->collectibles = c;
	return (p == 1 && e == 1 && c >= 1);
}

void	validate_map(t_game *game)
{
	if (!check_rectangular(game))
	{
		ft_putstr_fd("Error\nMap is not rectangular\n", 2);
		exit(1);
	}
	if (!check_walls(game))
	{
		ft_putstr_fd("Error\nMap not surrounded by walls\n", 2);
		exit(1);
	}
	if (!check_chars(game))
	{
		ft_putstr_fd("Error\nMap contains invalid characters\n", 2);
		exit(1);
	}
	if (!check_elements(game))
	{
		ft_putstr_fd("Error\nMap needs 1 P, 1 E, at least 1 C\n", 2);
		exit(1);
	}
}
