/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipe.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 10:53:28 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/25 14:09:11 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static pid_t	fork_left_node(t_global *global, t_sh_prompt *node, int *p_fd)
{
	pid_t	pid;

	pid = fork();
	if (pid < 0)
	{
		error_exit("pipe/fork", strerror(errno), 1);
		return (EXIT_FAILURE);
	}
	if (pid == 0)
	{
		global->is_child = true;
		signal_default();
		dup2(p_fd[1], STDOUT_FILENO);
		close(p_fd[0]);
		close(p_fd[1]);
		clean_exit(traverse_ast(global, node->left));
	}
	return (pid);
}

static pid_t	fork_right_node(t_global *global, t_sh_prompt *node, int *p_fd)
{
	pid_t	pid;

	pid = fork();
	if (pid < 0)
	{
		error_exit("pipe/fork", strerror(errno), 1);
		return (EXIT_FAILURE);
	}
	if (pid == 0)
	{
		global->is_child = true;
		signal_default();
		dup2(p_fd[0], STDIN_FILENO);
		close(p_fd[0]);
		close(p_fd[1]);
		clean_exit(traverse_ast(global, node->right));
	}
	return (pid);
}

int	create_pipe(t_global *global, t_sh_prompt *node)
{
	int		p_fd[2];
	pid_t	pid_left;
	pid_t	pid_right;
	int		status;

	if (pipe(p_fd) == -1)
		print_error("pipe", strerror(errno), 1);
	signal_ignore();
	pid_left = fork_left_node(global, node, p_fd);
	pid_right = fork_right_node(global, node, p_fd);
	close(p_fd[0]);
	close(p_fd[1]);
	waitpid(pid_left, NULL, 0);
	waitpid(pid_right, &status, 0);
	if (global->is_child == false)
		signal_init();
	return (WEXITSTATUS(status));
}
