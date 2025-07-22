/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/17 07:50:22 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/21 16:47:07 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static char	*number_to_str(unsigned int n, char *str, unsigned int n_length)
{
	const unsigned int	base = 10;
	char				number;

	str[--n_length] = '\0';
	while (n >= base)
	{
		number = '0' + (n % base);
		n_length--;
		str[n_length] = number;
		n /= base;
	}
	number = '0' + n;
	n_length--;
	str[n_length] = number;
	if (n_length == 1)
	{
		str[0] = '-';
	}
	return (str);
}

static unsigned int	int_length(int n)
{
	const unsigned int		base = 10;
	unsigned int			nb_length;
	unsigned int			nb;

	nb_length = 0;
	nb = (unsigned int)n;
	if (n < 0)
	{
		nb_length++;
		nb = n * -1;
	}
	while (nb >= base)
	{
		nb /= base;
		nb_length++;
	}
	nb_length += 2;
	return (nb_length);
}

char	*ft_itoa(int n, t_gc_context context)
{
	unsigned int	nb_length;
	unsigned int	nb;
	char			*str;

	nb_length = int_length(n);
	nb = (unsigned int)n;
	if (n < 0)
		nb = n * -1;
	str = gc_malloc(nb_length * sizeof(char), context);
	if (str == NULL)
		return (NULL);
	str = number_to_str(nb, str, nb_length);
	return (str);
}
