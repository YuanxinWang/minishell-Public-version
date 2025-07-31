/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_handler.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/11 10:03:30 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/29 11:41:15 by mausperg         ###   ########.fr       */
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
	(void)error_code;
	//ft_putstr_fd(" || Error Code: ", 2);
	//ft_putstr_fd(ft_itoa(error_code, ERROR), 2);
	ft_putstr_fd("\n", 2);
	//gc_free_context(ERROR);
}

// print a error massage, free_all and exit
void	error_exit(char *command, char *error_massage, int error_code)
{
	print_error(command, error_massage, error_code);
	gc_free_all();
	rl_clear_history();
	signal_default();
	fflush (stdout);
	fflush (stderr);
	exit(error_code);
}

// free_all and exit
void	clean_exit(int exit_code)
{
	gc_free_all();
	rl_clear_history();
	signal_default();
	fflush (stdout);
	fflush (stderr);
	exit(exit_code);
}

// print a erorr massage, free certain context -> ready to re-promt
void	syntax_error(char *token)
{
	ft_putstr_fd("minishell: syntax error near unexpected token `", 2);
	if (!token)
		ft_putstr_fd("newline", 2);
	else
		ft_putstr_fd(token, 2);
	ft_putstr_fd("'\n", 2);
}
