/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo_builtin.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 11:01:03 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/16 11:18:46 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void	print_arg(char **arg)
{
	int	i;

	i = 0;
	while (arg[i] != NULL)
	{
		ft_putstr_fd(arg[i], STDOUT_FILENO);
		i++;
	}
}

int	echo_builtin(char **arg)
{
	bool	n_flag;

	n_flag = false;
	if (arg != NULL && arg[0] != NULL)
	{
		if (ft_strncmp("-n", arg[0], 3) == 0)
			n_flag = true;
		if (n_flag)
			print_arg(&arg[1]);
		else
		{
			print_arg(arg);
			ft_putstr_fd("\n", STDOUT_FILENO);
		}
		return (EXIT_SUCCESS);
	}
	return (EXIT_FAILURE);
}
