/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 09:20:41 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/15 20:41:05 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

// The wait/wait pid has to be improved to forward the return value.
int	exec_cmd(t_global *global, t_sh_prompt *sh_promt)
{
	pid_t	pid;

	pid = fork();
    if (pid < 0) 
	{
		print_error(sh_promt->arg[0], strerror(errno), 1);
        return (EXIT_FAILURE);
    } 
	else if (pid == 0)
	{
		close(sh_promt->p_fd_to_close);
		dup2(sh_promt->fd_in, STDIN_FILENO);
		dup2(sh_promt->fd_out, STDOUT_FILENO);
		if (sh_promt->fd_in != STDIN_FILENO)
			close(sh_promt->fd_in);
		if (sh_promt->fd_out != STDOUT_FILENO)
			close(sh_promt->fd_out);
        if (execve(sh_promt->arg[0], sh_promt->arg, global->env) == -1)
		{
        	print_error(sh_promt->arg[0], strerror(errno), 1);
            exit(EXIT_FAILURE);
        }
    }
	else
	{
		
	}
	return (EXIT_SUCCESS);
}
