/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 09:20:41 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/25 09:58:15 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

// get the path of the executable
char	*get_path(char *cmd)
{
	char	*path_env;
	char	**path_spilt;
	char	*path_tmp;
	char	*path;
	int		i;

	path_env = ft_getenv("PATH", GET_PATH);
	path_spilt = ft_split(path_env, ':', GET_PATH);
	i = -1;
	while (path_spilt != NULL && path_spilt[++i] != NULL)
	{
		path_tmp = ft_strjoin(path_spilt[i], "/", GET_PATH);
		path = ft_strjoin(path_tmp, cmd, GET_PATH);
		gc_free(path_tmp);
		if (access(path, F_OK | X_OK) == 0)
			return (gc_free_context(GET_PATH), path);
		gc_free(path);
	}
	return (gc_free_context(GET_PATH), NULL);
}

// ToDo: remove (void)global;
// execute a singel command linke {"ls", "-la"}
int	exec_cmd(t_global *global, t_sh_prompt *sh_promt)
{
	pid_t	pid;
	int		status;
	char	*cmd_path;

	(void)global;
	cmd_path = sh_promt->arg[0];
	pid = fork();
	if (pid < 0)
		error_exit(sh_promt->arg[0], strerror(errno), 1);
	else if (pid == 0)
	{
		if (sh_promt->arg[0][0] != '/' &&
			ft_strncmp(sh_promt->arg[0], "./", 2) != 0)
			cmd_path = get_path(sh_promt->arg[0]);
		if (cmd_path == NULL)
			error_exit(sh_promt->arg[0], "command not found", 127);
		if (execve(cmd_path, sh_promt->arg, ft_getenv_array(true, EXEC)) == -1)
			error_exit(sh_promt->arg[0], strerror(errno), 127);
	}
	waitpid(pid, &status, 0);
	return (WEXITSTATUS(status));
}
