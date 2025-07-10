/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 09:21:02 by mausperg          #+#    #+#             */
/*   Updated: 2025/03/19 10:18:12 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memmove(void *dst, const void *src, size_t len)
{
	char		*s_dst;
	const char	*s_src;
	size_t		i;

	s_dst = (char *)dst;
	s_src = (const char *)src;
	if (s_dst < s_src)
	{
		i = 0;
		while (i < len)
		{
			s_dst[i] = s_src[i];
			i++;
		}
	}
	if (s_src < s_dst && len != 0)
	{
		i = len;
		while (--i > 0)
		{
			s_dst[i] = s_src[i];
		}
		s_dst[0] = s_src[0];
	}
	return ((void *)s_dst);
}
