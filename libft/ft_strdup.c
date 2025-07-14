/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yuawang <yuawang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/13 09:38:32 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/14 12:56:58 by yuawang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

// errno is set by malloc
char	*ft_strdup(const char *src)
{
	char	*copy;
	size_t	len;

	if (!src)
		return (NULL);
	len = ft_strlen(src) + 1;
	copy = malloc(sizeof(char) * len);
	if (copy == NULL)
		return (NULL);
	ft_strlcpy(copy, src, len);
	return (copy);
}
