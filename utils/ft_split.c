/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebin-ahm <ebin-ahm@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/18 16:38:09 by ebin-ahm          #+#    #+#             */
/*   Updated: 2026/05/07 21:47:11 by ebin-ahm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	count_words(char *str, char c)
{
	int	count;
	int	in_word;

	count = 0;
	in_word = 0;
	while (*str)
	{
		if (*str != c && !in_word)
		{
			in_word = 1;
			count++;
		}
		else if (*str == c)
			in_word = 0;
		str++;
	}
	return (count);
}

static char	*get_word(char *str, char c, int start, int end)
{
	char	*word;
	int		i;

	(void)c;
	word = malloc(end - start + 1);
	if (!word)
		return (NULL);
	i = 0;
	while (start < end)
		word[i++] = str[start++];
	word[i] = '\0';
	return (word);
}

static void	fill_result(char **result, char *str, char c)
{
	int	i;
	int	start;
	int	j;

	i = 0;
	j = 0;
	start = -1;
	while (str[i])
	{
		if (str[i] != c && start == -1)
			start = i;
		else if (str[i] == c && start != -1)
		{
			result[j++] = get_word(str, c, start, i);
			start = -1;
		}
		i++;
	}
	if (start != -1)
		result[j++] = get_word(str, c, start, i);
	result[j] = NULL;
}

char	**ft_split(char *str, char c)
{
	char	**result;

	result = malloc((count_words(str, c) + 1) * sizeof(char *));
	if (!result)
		return (NULL);
	fill_result(result, str, c);
	return (result);
}
