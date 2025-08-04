/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_builtin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 14:25:57 by mausperg          #+#    #+#             */
/*   Updated: 2025/08/04 17:12:44 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

// very simple CD function, needs to be improved (--, cd without arguments, ...)
// ToDo: fix correct execute for builtins fix error handling
int	cd_builtin(char **arg)
{
	char	*dir;

	if ((arg == NULL || arg[0] == NULL) || (ft_strncmp(arg[0], "--", 3) == 0))
	{
		dir = ft_getenv("HOME", CD_BUILTIN);
		if (dir == NULL)
			return (print_error("cd", "HOME not set"), EXIT_FAILURE);
	}
	else if (ft_strncmp(arg[0], "-", 2) == 0)
	{
		dir = ft_getenv("OLDPWD", CD_BUILTIN);
		if (dir == NULL)
			return (print_error("cd", "OLDPWD not set"), EXIT_FAILURE);
	}
	else
		dir = arg[0];
	if (chdir(dir) == -1)
	{
		gc_free_context(CD_BUILTIN);
		return (print_error("cd", strerror(errno)), EXIT_FAILURE);
	}
	update_pwd_env();
	return (gc_free_context(CD_BUILTIN), EXIT_SUCCESS);
}
