/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 11:22:34 by mausperg          #+#    #+#             */
/*   Updated: 2025/03/13 09:09:12 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strnstr(const char *haystack, const char *needle, size_t len)
{
	size_t	n_clout;
	size_t	h_count;
	size_t	equal;

	n_clout = 0;
	h_count = 0;
	equal = 0;
	while (needle[n_clout])
	{
		if (haystack[h_count + equal] == needle[n_clout]
			&& (h_count + equal) < len && haystack[h_count] != '\0')
		{
			n_clout++;
			equal++;
		}
		else
		{
			if (haystack[h_count] == '\0' || h_count == len)
				return (NULL);
			n_clout = 0;
			equal = 0;
			h_count++;
		}
	}
	return ((char *)&haystack[h_count]);
}
