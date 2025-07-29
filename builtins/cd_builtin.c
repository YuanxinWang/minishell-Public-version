/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_builtin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 14:25:57 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/29 11:58:53 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void	update_paht(void)
{
	char	*cwd;

	cwd = getcwd(NULL, 0);
	if (cwd == NULL)
	{
		error_exit("cd", strerror(errno), 1);
	}
	ft_setenv("OLDPWD", ft_getenv("PWD", CD_BUILTIN), true);
	ft_setenv("PWD", cwd, true);
	free(cwd);
}

// very simple CD function, needs to be improved (--, cd without arguments, ...)
// ToDo: fix correct execute for builtins fix error handling
int	cd_builtin(char **arg)
{
	if (arg != NULL && arg[0] != NULL)
	{
		if (arg[1] != NULL)
		{
			print_error("cd", "too many arguments", 1);
			return (EXIT_FAILURE);
		}
		if (chdir(arg[0]) == -1)
		{
			print_error("cd", strerror(errno), 1);
			return (EXIT_FAILURE);
		}
		update_paht();
		return (EXIT_SUCCESS);
	}
	return (EXIT_FAILURE);
}
