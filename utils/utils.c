/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 11:01:31 by mausperg          #+#    #+#             */
/*   Updated: 2025/08/04 10:56:23 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static size_t	ft_whitspaces_count_split(char const *s)
{
	size_t	i;
	size_t	count_split;
	char	word_start;

	count_split = 0;
	word_start = 1;
	i = 0;
	while (s[i])
	{
		if (word_start == 0 && ft_isspace(s[i]))
		{
			word_start = 1;
		}
		else if (word_start == 1 && !ft_isspace(s[i]))
		{
			count_split++;
			word_start = 0;
		}
		i++;
	}
	return (count_split);
}

static void	ft_whitspaces_get_substr(char **str, char const *s,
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
		if (word_start == 0 && ft_isspace(s[i]))
			word_start = 1;
		else if (word_start == 1 && !ft_isspace(s[i]))
		{
			j = 1;
			while (!ft_isspace(s[i + j]) && s[i + j] != '\0')
				j++;
			str[count_split] = ft_substr(s, i, j, context);
			count_split++;
			word_start = 0;
		}
	}
}

char	**split_by_whitspaces(char const *s, t_gc_context context)
{
	char	**str;
	size_t	count_split;

	if (!s)
		return (NULL);
	count_split = ft_whitspaces_count_split(s);
	str = gc_malloc((count_split + 1) * sizeof(char *), context);
	ft_whitspaces_get_substr(str, s, context);
	str[count_split] = NULL;
	return (str);
}

void	ft_array_copy(char **dst, char **src, t_gc_context context)
{
	int	i;

	i = 0;
	while (src != NULL && src[i] != NULL)
	{
		dst[i] = ft_strdup(src[i], context);
		i++;
	}
	dst[i] = NULL;
}

char	**ft_array_join(char **ptr1, char **ptr2, t_gc_context context)
{
	int		i;
	int		j;
	char	**tmp;

	i = 0;
	while (ptr1 != NULL && ptr1[i] != NULL)
		i++;
	j = 0;
	while (ptr2 != NULL && ptr2[j] != NULL)
		j++;
	tmp = gc_malloc(sizeof(char *) * (i + j + 1), context);
	ft_array_copy(tmp, ptr1, context);
	ft_array_copy(&tmp[i], ptr2, context);
	return (tmp);
}
