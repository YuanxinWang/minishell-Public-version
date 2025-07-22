/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/13 13:44:00 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/22 10:10:23 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_substr(char const *s, unsigned int start, size_t len,
			t_gc_context context)
{
	char	*start_str;
	char	*substr;
	size_t	i;

	if (start > ft_strlen(s))
	{
		len = 0;
		start_str = (char *)s;
	}
	else
		start_str = (char *)&s[start];
	if (ft_strlen(start_str) <= len)
		len = ft_strlen(start_str);
	substr = gc_malloc((len + 1) * sizeof(char), context);
	if (substr == NULL)
		return (NULL);
	i = 0;
	while (i < len && start_str[i] != '\0')
	{
		substr[i] = start_str[i];
		i++;
	}
	substr[i] = '\0';
	return (substr);
}
