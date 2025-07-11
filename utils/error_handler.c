/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_handler.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/11 10:03:30 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/11 10:17:09 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	error_exit(char *error_massage, int error_code)
{
	ft_putstr_fd("Error: ", 2);
	ft_putstr_fd(error_massage, 2);
	ft_putstr_fd(" Error Code: ", 2);
	ft_putstr_fd(ft_itoa(error_code), 2);
	ft_putstr_fd("\n", 2);
	exit(EXIT_FAILURE);
}
