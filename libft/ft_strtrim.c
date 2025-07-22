/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/14 08:08:59 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/22 10:06:24 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_to_remove(char s1, char const *set)
{
	size_t	i;

	i = 0;
	while (set[i])
	{
		if (s1 == set[i])
		{
			return (1);
		}
		i++;
	}
	return (0);
}

static char	*ft_check_str_start(char const *s1, char const *set)
{
	size_t	i;

	i = 0;
	while (s1[i])
	{
		if (!ft_to_remove(s1[i], set))
		{
			return ((char *)&s1[i]);
		}
		i++;
	}
	return ((char *)&s1[i]);
}

static char	*ft_check_str_end(char const *s1, char const *set)
{
	size_t	i;

	i = ft_strlen(s1);
	while (i > 0)
	{
		i--;
		if (!ft_to_remove(s1[i], set))
		{
			return ((char *)&s1[i + 1]);
		}
	}
	return ((char *)&s1[i]);
}

char	*ft_strtrim(char const *s1, char const *set, t_gc_context context)
{
	size_t	i;
	char	*s1_start;
	char	*s1_end;
	char	*str_return;

	if (!s1)
		return (NULL);
	s1_start = ft_check_str_start(s1, set);
	s1_end = ft_check_str_end(s1_start, set);
	str_return = gc_malloc(((s1_end - s1_start) + 1) * sizeof(char), context);
	if (str_return == NULL)
		return (NULL);
	i = 0;
	while (&s1_start[i] < s1_end)
	{
		str_return[i] = s1_start[i];
		i++;
	}
	str_return[i] = '\0';
	return (str_return);
}
