/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo_builtin.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 11:01:03 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/29 15:01:22 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void	print_arg(char **arg)
{
	int	i;

	i = 0;
	while (arg[i] != NULL)
	{
		if (i != 0)
			ft_putstr_fd(" ", STDOUT_FILENO);
		ft_putstr_fd(arg[i], STDOUT_FILENO);
		i++;
	}
}

int	echo_builtin(char **arg)
{
	bool	n_flag;
	int		i;
	int		j;

	n_flag = false;
	if (arg != NULL && arg[0] != NULL)
	{
		i = -1;
		while (arg[++i] != NULL &&  ft_strncmp("-n", arg[i], 2) == 0)
		{
			j = 1;
			while (arg[i][j] == 'n')
				j++;
			if (arg[i][j] == '\0')
				n_flag = true;
		}
		if (n_flag)
			print_arg(&arg[i]);
		else
		{
			print_arg(arg);
			ft_putstr_fd("\n", STDOUT_FILENO);
		}
		return (EXIT_SUCCESS);
	}
	return (EXIT_FAILURE);
}
