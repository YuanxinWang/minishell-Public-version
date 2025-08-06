/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/16 09:26:36 by mausperg          #+#    #+#             */
/*   Updated: 2025/04/23 10:53:38 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static char	buffer[BUFFER_SIZE];
	char		*line;
	ssize_t		b_read;
	ssize_t		i;

	line = NULL;
	b_read = 1;
	while (b_read != 0)
	{
		i = 0;
		while (buffer[i] != '\0' && (i + 1) != BUFFER_SIZE && buffer[i] != '\n')
			i++;
		if (buffer[i] == '\n')
			return (extract_line_from_buffer(buffer, line, (i + 1), '\n'));
		if ((i + 1) == BUFFER_SIZE && buffer[i] != '\0')
			i++;
		line = extract_line_from_buffer(buffer, line, (i), '\0');
		b_read = read(fd, buffer, BUFFER_SIZE);
		if (line == NULL || b_read == -1 || (b_read == 0 && line[0] == '\0'))
			return (free(line), NULL);
	}
	return (line);
}
