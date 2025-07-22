/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/14 09:57:28 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/22 10:31:47 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static char	**ft_free(char **str, size_t count_split)
{
	count_split++;
	while (count_split != 0)
	{
		count_split--;
		free(str[count_split]);
	}
	free(str);
	return (NULL);
}

static size_t	ft_count_split(char const *s, char c)
{
	size_t	i;
	size_t	count_split;
	char	word_start;

	count_split = 0;
	word_start = 1;
	i = 0;
	while (s[i])
	{
		if (word_start == 0 && s[i] == c)
		{
			word_start = 1;
		}
		else if (word_start == 1 && s[i] != c)
		{
			count_split++;
			word_start = 0;
		}
		i++;
	}
	return (count_split);
}

static char	**ft_get_substr(char **str, char const *s, char c,
				t_gc_context context)
{
	size_t	i;
	size_t	j;
	size_t	count_split;
	char	word_start;

	count_split = 0;
	word_start = 1;
	i = -1;
	while (s[++i])
	{
		if (word_start == 0 && s[i] == c)
			word_start = 1;
		else if (word_start == 1 && s[i] != c)
		{
			j = 1;
			while (s[i + j] != c && s[i + j] != '\0')
				j++;
			str[count_split] = ft_substr(s, i, j, context);
			if (str[count_split] == NULL)
				return (ft_free(str, count_split));
			count_split++;
			word_start = 0;
		}
	}
	return (str);
}

char	**ft_split(char const *s, char c, t_gc_context context)
{
	char	**str;
	size_t	count_split;

	if (!s)
		return (NULL);
	count_split = ft_count_split(s, c);
	str = gc_malloc((count_split + 1) * sizeof(char *), context);
	if (str == NULL)
		return (NULL);
	str = ft_get_substr(str, s, c, context);
	if (str != NULL)
		str[count_split] = NULL;
	return (str);
}
