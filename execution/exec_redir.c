/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_redir.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 13:47:30 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/16 14:20:01 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	create_input_redir(t_global *global, t_sh_prompt *node)
{
	pid_t	pid;
	int		fd;
	int		status;

	pid = fork();
	if (pid < 0)
	{
		print_error("input_redir/fork", strerror(errno), 1);
		return (EXIT_FAILURE);
	}
	if (pid == 0)
	{
		fd = open(node->arg[0], O_RDONLY);
		if (fd == -1)
		{
			print_error("input_redir/open", strerror(errno), 1);
			return (EXIT_FAILURE);
		}
		dup2(fd, STDIN_FILENO);
		close(fd);
		exit(traverse_ast(global, node->left));
	}
	waitpid(pid, &status, 0);
	return (WEXITSTATUS(status));
}

int	create_output_redir(t_global *global, t_sh_prompt *node)
{
	pid_t	pid;
	int		fd;
	int		status;

	pid = fork();
	if (pid < 0)
	{
		print_error("create_output_redir/fork", strerror(errno), 1);
		return (EXIT_FAILURE);
	}
	if (pid == 0)
	{
		fd = open(node->arg[0], O_WRONLY | O_CREAT | O_TRUNC, 0644);
		if (fd == -1)
		{
			print_error("create_output_redir/open", strerror(errno), 1);
			return (EXIT_FAILURE);
		}
		dup2(fd, STDOUT_FILENO);
		close(fd);
		exit(traverse_ast(global, node->left));
	}
	waitpid(pid, &status, 0);
	return (WEXITSTATUS(status));
}

int	create_append_redir(t_global *global, t_sh_prompt *node)
{
	pid_t	pid;
	int		fd;
	int		status;

	pid = fork();
	if (pid < 0)
	{
		print_error("create_append_redir/fork", strerror(errno), 1);
		return (EXIT_FAILURE);
	}
	if (pid == 0)
	{
		fd = open(node->arg[0], O_WRONLY | O_CREAT | O_APPEND, 0644);
		if (fd == -1)
		{
			print_error("create_append_redir/open", strerror(errno), 1);
			return (EXIT_FAILURE);
		}
		dup2(fd, STDOUT_FILENO);
		close(fd);
		exit(traverse_ast(global, node->left));
	}
	waitpid(pid, &status, 0);
	return (WEXITSTATUS(status));
}
