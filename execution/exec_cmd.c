/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 09:20:41 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/16 11:15:10 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

// The wait/wait pid has to be improved to forward the return value.
int	exec_cmd(t_global *global, t_sh_prompt *sh_promt)
{
	pid_t	pid;
	int		status;

	pid = fork();
	if (pid < 0)
	{
		print_error(sh_promt->arg[0], strerror(errno), 1);
		return (EXIT_FAILURE);
	}
	else if (pid == 0)
	{
		if (execve(sh_promt->arg[0], sh_promt->arg, global->env) == -1)
		{
			print_error(sh_promt->arg[0], strerror(errno), 1);
			exit(EXIT_FAILURE);
		}
	}
	waitpid(pid, &status, 0);
	return (WEXITSTATUS(status));
}
