/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 12:22:21 by mausperg          #+#    #+#             */
/*   Updated: 2025/03/19 10:19:08 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcat(char *dst, const char *src, size_t dstsize)
{
	size_t	full_size;
	size_t	dst_length;
	size_t	space_in_str;
	size_t	i;

	i = 0;
	while (src[i])
		i++;
	dst_length = 0;
	while (dst[dst_length] && dst_length < dstsize)
		dst_length++;
	full_size = dst_length + i;
	if (dstsize < (dst_length + 1))
		return (full_size);
	space_in_str = dstsize - dst_length - 1;
	i = 0;
	while (space_in_str != 0 && src[i] != '\0')
	{
		dst[dst_length + i] = src[i];
		i++;
		space_in_str--;
	}
	dst[dst_length + i] = '\0';
	return (full_size);
}
