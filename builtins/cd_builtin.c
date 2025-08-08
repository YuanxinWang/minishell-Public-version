/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_builtin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 14:25:57 by mausperg          #+#    #+#             */
/*   Updated: 2025/08/08 13:43:30 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	cd_builtin(char **arg)
{
	char	*dir;

	if ((arg == NULL || arg[0] == NULL) || (ft_strncmp(arg[0], "--", 3) == 0))
	{
		dir = ft_getenv("HOME", EXEC);
		if (dir == NULL)
			return (print_error("cd", "HOME not set"), EXIT_FAILURE);
	}
	else if (ft_strncmp(arg[0], "-", 2) == 0)
	{
		dir = ft_getenv("OLDPWD", EXEC);
		if (dir == NULL)
			return (print_error("cd", "OLDPWD not set"), EXIT_FAILURE);
		ft_putendl_fd(dir, STDOUT_FILENO);
	}
	else
		dir = arg[0];
	if (chdir(dir) == -1)
	{
		print_error(ft_strjoin("cd: ", dir, EXEC), strerror(errno));
		return (EXIT_FAILURE);
	}
	update_pwd_env();
	return (EXIT_SUCCESS);
}
