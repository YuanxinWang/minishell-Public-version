/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/13 09:38:32 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/21 16:47:45 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

// errno is set by malloc
char	*ft_strdup(const char *src, t_gc_context context)
{
	char	*copy;
	size_t	len;

	if (!src)
		return (NULL);
	len = ft_strlen(src) + 1;
	copy = gc_malloc(sizeof(char) * len, context);
	if (copy == NULL)
		return (NULL);
	ft_strlcpy(copy, src, len);
	return (copy);
}
