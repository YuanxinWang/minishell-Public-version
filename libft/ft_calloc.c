/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/13 09:02:24 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/21 16:46:37 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_calloc(size_t count, size_t size, t_gc_context context)
{
	size_t	i;
	size_t	bytes;
	char	*str;

	if (size != 0 && count > SIZE_MAX / size)
		return (NULL);
	bytes = count * size;
	str = gc_malloc(bytes * sizeof(char), context);
	if (str == NULL)
	{
		return (NULL);
	}
	i = 0;
	while (i < bytes)
	{
		str[i] = 0;
		i++;
	}
	return ((void *)str);
}
