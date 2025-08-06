/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/16 09:27:28 by mausperg          #+#    #+#             */
/*   Updated: 2025/08/05 13:59:55 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <unistd.h>
# include <stdlib.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 80
# endif

char	*get_next_line(int fd);
char	*extract_line_from_buffer(char	*buffer, char *line, ssize_t i, char c);
size_t	gnl_strlcpy(char *dst, const char *src, size_t dstsize);
void	*gnl_memset(void *b, int c, size_t len);
size_t	gnl_strlen(const char *s);
void	*gnl_memcpy(void *dst, const void *src, size_t n);

#endif