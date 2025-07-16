/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipe.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 10:53:28 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/16 13:54:33 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

pid_t	fork_left_node(t_global *global, t_sh_prompt *node, int *p_fd)
{
	pid_t	pid;

	pid = fork();
	if (pid < 0)
	{
		print_error("pipe/fork", strerror(errno), 1);
		return (EXIT_FAILURE);
	}
	if (pid == 0)
	{
		dup2(p_fd[1], STDOUT_FILENO);
		close(p_fd[0]);
		close(p_fd[1]);
		exit(traverse_ast(global, node->left));
	}
	return (pid);
}

pid_t	fork_right_node(t_global *global, t_sh_prompt *node, int *p_fd)
{
	pid_t	pid;

	pid = fork();
	if (pid < 0)
	{
		print_error("pipe/fork", strerror(errno), 1);
		return (EXIT_FAILURE);
	}
	if (pid == 0)
	{
		dup2(p_fd[0], STDIN_FILENO);
		close(p_fd[0]);
		close(p_fd[1]);
		exit(traverse_ast(global, node->right));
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
	pid_left = fork_left_node(global, node, p_fd);
	pid_right = fork_right_node(global, node, p_fd);
	close(p_fd[0]);
	close(p_fd[1]);
	waitpid(pid_left, &status, 0); // warte auf rechte Seite (meist entscheidend)
	waitpid(pid_right, NULL, 0);
	return (WEXITSTATUS(status));
}
