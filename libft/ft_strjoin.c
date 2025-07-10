/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/13 18:53:02 by mausperg          #+#    #+#             */
/*   Updated: 2025/03/18 16:50:05 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strjoin(char const *s1, char const *s2)
{
	size_t	s1_len;
	size_t	s2_len;
	char	*strjoin;

	s1_len = ft_strlen(s1);
	s2_len = ft_strlen(s2);
	strjoin = malloc((s1_len + s2_len + 1) * sizeof(char));
	if (strjoin == NULL)
		return (NULL);
	ft_strlcpy(strjoin, s1, s1_len + 1);
	ft_strlcpy(&strjoin[s1_len], s2, s2_len + 1);
	return (strjoin);
}
