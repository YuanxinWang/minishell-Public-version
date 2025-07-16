/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 09:20:41 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/16 15:49:04 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	ft_free_split(char **str_spilt)
{
	size_t	i;

	i = 0;
	while (str_spilt[i])
	{
		free(str_spilt[i]);
		i++;
	}
	free(str_spilt);
}

// ToDo: remove getenv() and use the global.env;
char	*get_path(char *cmd)
{
	char	*path_env;
	char	**path_spilt;
	char	*path_tmp;
	char	*path;
	int		i;

	path_env = getenv("PATH");
	path_spilt = ft_split(path_env, ':');
	i = -1;
	while (path_spilt[++i] != NULL)
	{
		path_tmp = ft_strjoin(path_spilt[i], "/");
		if (path_tmp == NULL)
			return (ft_free_split(path_spilt), cmd);
		path = ft_strjoin(path_tmp, cmd);
		free(path_tmp);
		if (access(path, F_OK | X_OK) == 0)
		{
			ft_free_split(path_spilt);
			return (path);
		}
		free(path);
	}
	return (ft_free_split(path_spilt), NULL);
}

// The wait/wait pid has to be improved to forward the return value.
int	exec_cmd(t_global *global, t_sh_prompt *sh_promt)
{
	pid_t	pid;
	int		status;
	char	*cmd_path;

	cmd_path = sh_promt->arg[0];
	pid = fork();
	if (pid < 0)
	{
		print_error(sh_promt->arg[0], strerror(errno), 1);
		return (EXIT_FAILURE);
	}
	else if (pid == 0)
	{
		if (sh_promt->arg[0][0] != '/' && ft_strncmp(sh_promt->arg[0], "./", 2) != 0)
			cmd_path = get_path(sh_promt->arg[0]);
		if (execve(cmd_path, sh_promt->arg, global->env) == -1)
		{
			if (cmd_path == NULL)
				print_error(sh_promt->arg[0], "command not found", 127);
			else
				print_error(sh_promt->arg[0], strerror(errno), 127);
			exit(127);
		}
	}
	waitpid(pid, &status, 0);
	return (WEXITSTATUS(status));
}
