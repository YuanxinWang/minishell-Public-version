/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yuawang <yuawang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 12:22:21 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/14 13:16:01 by yuawang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcat(char *dst, const char *src, size_t dstsize)
{
	size_t	full_size;
	size_t	dst_length;
	size_t	space_in_str;
	size_t	i;

	i = ft_strlen(src);
	dst_length = 0;
	if (dst)
	{
		while (dst[dst_length] && dst_length < dstsize)
			dst_length++;
	}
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
