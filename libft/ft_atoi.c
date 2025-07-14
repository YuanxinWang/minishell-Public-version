/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yuawang <yuawang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 14:43:08 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/14 12:33:04 by yuawang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_potenz(int count)
{
	int	i;
	int	potenz;

	i = -1;
	potenz = 1;
	count--;
	while (++i < count)
		potenz *= 10 ;
	return (potenz);
}

static int	ft_check_polarity(char **str)
{
	int	i;

	i = 0;
	while (str[0][i] == ' ' || str[0][i] == '\t' || str[0][i] == '\n'
		|| str[0][i] == '\v' || str[0][i] == '\f' || str[0][i] == '\r')
		i++;
	if (str[0][i] == '-')
	{
		str[0] = &str[0][i + 1];
		return (-1);
	}
	if (str[0][i] == '+')
	{
		str[0] = &str[0][i + 1];
		return (1);
	}
	str[0] = &str[0][i];
	return (1);
}

// skip space
// check for polarity (+/-) + move the pointer
// check where the number ends
// convert the number
int	ft_atoi(const char *str)
{
	int		i;
	int		j;
	int		polarity;
	int		num;
	char	*input_str;

	if (!str)
		return (0);
	input_str = (char *)str;
	polarity = ft_check_polarity(&input_str);
	num = 0;
	i = 0;
	if (input_str[i] >= '0' && input_str[i] <= '9')
	{
		while (input_str[i] >= '0' && input_str[i] <= '9')
			i++;
		j = 0;
		while (i > 0)
		{
			num += (input_str[j] - '0') * ft_potenz(i);
			j++;
			i--;
		}
		return (num * polarity);
	}
	else
		return (0);
}
