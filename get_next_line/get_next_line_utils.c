/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/16 09:27:31 by mausperg          #+#    #+#             */
/*   Updated: 2025/08/05 14:01:58 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*extract_line_from_buffer(char	*buffer, char *line, ssize_t i, char c)
{
	char	*tmp;
	ssize_t	str_len;
	ssize_t	len_n;

	tmp = line;
	str_len = gnl_strlen(tmp);
	len_n = 1;
	line = (char *)malloc((str_len + i + len_n) * sizeof(char));
	if (line == NULL)
		return (free(tmp), NULL);
	gnl_strlcpy(line, tmp, str_len + 1);
	free(tmp);
	gnl_strlcpy(&line[str_len], buffer, i + len_n);
	if (c == '\n' && i != BUFFER_SIZE)
	{
		gnl_memcpy(buffer, &buffer[i], (BUFFER_SIZE - i));
		gnl_memset(&buffer[(BUFFER_SIZE - i)], 0, (i));
		return (line);
	}
	gnl_memset(buffer, 0, BUFFER_SIZE);
	return (line);
}

size_t	gnl_strlcpy(char *dst, const char *src, size_t dstsize)
{
	size_t	i;

	i = 0;
	if (src == NULL)
		return (0);
	while (dstsize != 0 && i < (dstsize - 1) && src[i] != '\0')
	{
		dst[i] = src[i];
		i++;
	}
	if (dstsize != 0)
		dst[i] = '\0';
	return (i);
}

void	*gnl_memset(void *b, int c, size_t len)
{
	char	*str;
	size_t	i;

	str = (char *)b;
	i = 0;
	while (i < len)
	{
		str[i] = (unsigned char)c;
		i++;
	}
	return (b);
}

size_t	gnl_strlen(const char *s)
{
	size_t	i;

	if (!s)
		return (0);
	i = 0;
	while (s[i])
	{
		i++;
	}
	return (i);
}


void	*gnl_memcpy(void *dst, const void *src, size_t n)
{
	char		*s_dst;
	const char	*s_src;
	size_t		i;

	if (dst == NULL && src == NULL)
		return (NULL);
	s_dst = (char *)dst;
	s_src = (const char *)src;
	i = 0;
	while (i < n)
	{
		s_dst[i] = s_src[i];
		i++;
	}
	return (s_dst);
}
