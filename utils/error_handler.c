/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_handler.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/11 10:03:30 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/22 11:05:54 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

// print only a error massage
void	print_error(char *command, char *error_massage, int error_code)
{
	ft_putstr_fd("minishell: ", 2);
	ft_putstr_fd(command, 2);
	ft_putstr_fd(": ", 2);
	ft_putstr_fd(error_massage, 2);
	ft_putstr_fd(" || Error Code: ", 2);
	ft_putstr_fd(ft_itoa(error_code, ERROR), 2);
	ft_putstr_fd("\n", 2);
	gc_free_context(ERROR);
}

// print a error massage, free_all and exit
void	error_exit(char *command, char *error_massage, int error_code)
{
	print_error(command, error_massage, error_code);
	gc_free_all();
	exit(error_code);
}

// free_all and exit
void	clean_exit(int exit_code)
{
	gc_free_all();
	exit(exit_code);
}
