/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parser.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebin-ahm <ebin-ahm@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/18 16:49:01 by ebin-ahm          #+#    #+#             */
/*   Updated: 2026/05/08 18:04:04 by ebin-ahm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static char	*read_file(int fd)
{
	char	*content;
	char	*line;
	char	*tmp;

	content = ft_strdup("");
	line = get_next_line(fd);
	while (line)
	{
		tmp = ft_strjoin(content, line);
		free(content);
		free(line);
		content = tmp;
		line = get_next_line(fd);
	}
	return (content);
}

static int	has_empty_lines(char *content)
{
	int	index;

	index = 0;
	while (content[index])
	{
		if (content[index] == '\n' && content[index + 1] == '\n')
			return (1);
		index++;
	}
	return (0);
}

static void	get_player_pos(t_game *game)
{
	int	y;
	int	x;

	y = 0;
	while (y < game->map_height)
	{
		x = 0;
		while (x < game->map_width)
		{
			if (game->map[y][x] == 'P')
			{
				game->player_x = x;
				game->player_y = y;
			}
			x++;
		}
		y++;
	}
}

void	count_elements(char *row, int *p, int *e, int *c)
{
	int	x;

	x = 0;
	while (row[x])
	{
		if (row[x] == 'P')
			(*p)++;
		else if (row[x] == 'E')
			(*e)++;
		else if (row[x] == 'C')
			(*c)++;
		x++;
	}
}

void	parse_map(t_game *game, char *filename)
{
	int		fd;
	char	*content;

	fd = open(filename, O_RDONLY);
	if (fd < 0)
	{
		ft_putstr_fd("Error\nCannot open map file\n", 2);
		exit(1);
	}
	content = read_file(fd);
	close(fd);
	if (has_empty_lines(content))
	{
		free(content);
		ft_putstr_fd("Error\nMap contains empty lines\n", 2);
		exit(1);
	}
	game->map = ft_split(content, '\n');
	free(content);
	game->map_height = 0;
	while (game->map[game->map_height])
		game->map_height++;
	game->map_width = ft_strlen(game->map[0]);
	get_player_pos(game);
}
