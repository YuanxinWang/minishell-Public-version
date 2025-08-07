/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 09:20:41 by mausperg          #+#    #+#             */
/*   Updated: 2025/08/07 11:22:42 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

// get the path of the executable
char	*get_path(char *cmd, t_gc_context context)
{
	char	*path_env;
	char	**path_spilt;
	char	*path_tmp;
	char	*path;
	int		i;

	path_env = ft_getenv("PATH", GET_PATH);
	if (path_env == NULL)
		return(ft_strjoin("./", cmd, context));
	path_spilt = ft_split(path_env, ':', GET_PATH);
	i = -1;
	while (path_spilt != NULL && path_spilt[++i] != NULL)
	{
		path_tmp = ft_strjoin(path_spilt[i], "/", GET_PATH);
		path = ft_strjoin(path_tmp, cmd, context);
		gc_free(path_tmp);
		if (access(path, F_OK) == 0)
			return (gc_free_context(GET_PATH), path);
		gc_free(path);
	}
	return (gc_free_context(GET_PATH), NULL);
}

static void	exec_command_in_child(t_sh_prompt *sh_promt)
{
	char		*cmd_path;
	struct stat	path_stat;

	cmd_path = sh_promt->arg[0];
	signal_default();
	if (cmd_path == NULL || cmd_path[0] == '\0')
		error_exit(sh_promt->arg[0], "command not found", 127);
	if (cmd_path[0] != '/' &&
		ft_strncmp(cmd_path, "./", 2) != 0 &&
		ft_strncmp(cmd_path, "..", 2) != 0)
		cmd_path = get_path(cmd_path, EXEC_CMD);
	if (cmd_path == NULL || cmd_path[0] == '\0')
		error_exit(sh_promt->arg[0], "command not found", 127);
	if (stat(cmd_path, &path_stat) != 0)
		error_exit(sh_promt->arg[0], strerror(errno), 127);
	if (S_ISDIR(path_stat.st_mode))
		error_exit(sh_promt->arg[0], "is a directory", 126);
	if (execve(cmd_path, sh_promt->arg, ft_getenv_array(true, EXEC_CMD)) == -1)
	{
		if (errno == EACCES)
			error_exit(sh_promt->arg[0], strerror(errno), 126);
		error_exit(sh_promt->arg[0], strerror(errno), 127);
	}
}

// execute a singel command linke {"ls", "-la"}
int	exec_cmd(t_sh_prompt *sh_promt)
{
	pid_t	pid;
	int		status;

	signal_ignore();
	pid = fork();
	if (pid < 0)
		error_exit("fork", strerror(errno), 1);
	else if (pid == 0)
	{
		exec_command_in_child(sh_promt);
	}
	waitpid(pid, &status, 0);
	if (global_holder()->is_child == false)
		init_signal();
	return (WEXITSTATUS(status));
}
