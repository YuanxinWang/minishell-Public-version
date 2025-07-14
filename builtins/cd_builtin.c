/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_builtin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 14:25:57 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/14 14:46:42 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

// very simple CD function, needs to be improved (--, cd without arguments, ...)
int	cd_builtin(char **arg)
{
	if (arg != NULL && arg[0] != NULL)
	{
		if (arg[1] != NULL)
		{
			error_builtin("cd", "too many arguments", 1);
			return (EXIT_FAILURE);
		}
		if (chdir(arg[0]) == -1)
		{
			error_builtin("cd", strerror(errno), 1);
			return (EXIT_FAILURE);
		} 
	}
	return (EXIT_SUCCESS);
}
