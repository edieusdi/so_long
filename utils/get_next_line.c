/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebin-ahm <ebin-ahm@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/18 16:52:41 by ebin-ahm          #+#    #+#             */
/*   Updated: 2026/05/07 21:05:33 by ebin-ahm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	has_newline(char *str)
{
	while (*str)
	{
		if (*str == '\n')
			return (1);
		str++;
	}
	return (0);
}

static char	*extract_line(char *buffer)
{
	int		i;
	char	*line;

	i = 0;
	while (buffer[i] && buffer[i] != '\n')
		i++;
	if (buffer[i] == '\n')
		i++;
	line = malloc(i + 1);
	if (!line)
		return (NULL);
	ft_memcpy(line, buffer, i);
	line[i] = '\0';
	return (line);
}

static char	*remaining(char *buffer)
{
	int		i;
	char	*rest;

	i = 0;
	while (buffer[i] && buffer[i] != '\n')
		i++;
	if (!buffer[i])
		return (free(buffer), NULL);
	rest = ft_strdup(buffer + i + 1);
	free(buffer);
	return (rest);
}

static int	fill_buffer(int fd, char **buffer)
{
	char	tmp[BUFFER_SIZE + 1];
	char	*joined;
	int		bytes;

	bytes = read(fd, tmp, BUFFER_SIZE);
	if (bytes <= 0)
		return (0);
	tmp[bytes] = '\0';
	if (*buffer)
		joined = ft_strjoin(*buffer, tmp);
	else
		joined = ft_strdup(tmp);
	free(*buffer);
	*buffer = joined;
	return (1);
}

char	*get_next_line(int fd)
{
	static char	*buffer;
	char		*joined;

	while (!buffer || !has_newline(buffer))
		if (!fill_buffer(fd, &buffer))
			break ;
	if (!buffer || !*buffer)
	{
		free(buffer);
		buffer = NULL;
		return (NULL);
	}
	joined = extract_line(buffer);
	buffer = remaining(buffer);
	return (joined);
}
