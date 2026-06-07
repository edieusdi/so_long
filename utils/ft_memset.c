/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memset.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebin-ahm <ebin-ahm@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/07 15:40:16 by ebin-ahm          #+#    #+#             */
/*   Updated: 2026/05/07 21:47:08 by ebin-ahm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	*ft_memset(void *ptr, int value, int size)
{
	unsigned char	*byte_ptr;
	int				index;

	byte_ptr = (unsigned char *)ptr;
	index = 0;
	while (index < size)
	{
		byte_ptr[index] = (unsigned char)value;
		index++;
	}
	return (ptr);
}
