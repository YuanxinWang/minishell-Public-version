/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yuawang <yuawang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/10 14:40:26 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/14 12:56:21 by yuawang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strchr(const char *s, int c)
{
	size_t	i;

	if (!s)
		return (NULL);
	i = 0;
	while (1)
	{
		if (s[i] == (char)c)
		{
			return ((char *)&s[i]);
		}
		if (s[i] == '\0')
			return (NULL);
		i++;
	}
}
