/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_builtin.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/11 10:03:30 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/14 13:22:42 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	error_builtin(char *command, char *error_massage, int error_code)
{
	ft_putstr_fd("minishell: ", 2);
	ft_putstr_fd(command, 2);
	ft_putstr_fd(": ", 2);
	ft_putstr_fd(error_massage, 2);
	ft_putstr_fd(" || Error Code: ", 2);
	ft_putstr_fd(ft_itoa(error_code), 2);
	ft_putstr_fd("\n", 2);
}
