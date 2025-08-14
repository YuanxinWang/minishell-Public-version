/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_heredoc.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/29 16:08:01 by mausperg          #+#    #+#             */
/*   Updated: 2025/08/14 10:17:15 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static bool	remove_qouts(char *str)
{
	int		i;
	int		j;
	bool	is_qouted;

	is_qouted = false;
	i = 0;
	j = -1;
	while (str[i] != '\0')
	{
		if (str[i] != '\'' && str[i] != '\"')
			str[++j] = str[i];
		else
			is_qouted = true;
		i++;
	}
	str[++j] = '\0';
	return (is_qouted);
}

static char	*take_heredoc_input(char *delimiter)
{
	char	*line;
	char	*tmp;
	char	*tmp2;
	char	*heredoc_input;

	heredoc_input = NULL;
	while (1)
	{
		line = readline(">");
		if (line == NULL)
			return (heredoc_input);
		if (ft_strncmp(delimiter, line, ft_strlen(delimiter) + 1) == 0)
			return (free(line), heredoc_input);
		tmp = ft_strjoin(line, "\n", EXEC);
		free(line);
		tmp2 = heredoc_input;
		if (heredoc_input == NULL)
			heredoc_input = "";
		heredoc_input = ft_strjoin(heredoc_input, tmp, EXEC);
		gc_free(tmp);
		gc_free(tmp2);
	}
}

static void	take_input_in_child(t_sh_prompt *node)
{
	bool	is_qouted;
	char	*heredoc_input;

	g_is_signal_received = 0;
	heredoc_signal();
	is_qouted = remove_qouts(node->arg[0]);
	heredoc_input = take_heredoc_input(node->arg[0]);
	if (heredoc_input == NULL)
	{
		node->arg[0] = NULL;
		return ;
	}
	if (!is_qouted)
		heredoc_input = expand_env(heredoc_input, EXEC);
	node->arg[0] = heredoc_input;
}

static pid_t	write_heredoc_input_to_pipe(char *user_input, int *p_fd)
{
	pid_t	pid;

	pid = fork();
	if (pid < 0)
		error_exit("fork", strerror(errno), 1);
	if (pid == 0)
	{
		close(p_fd[0]);
		ft_putstr_fd(user_input, p_fd[1]);
		close(p_fd[1]);
		clean_exit(0);
	}
	return (pid);
}

int	create_heredoc(t_sh_prompt *node, bool pre_process)
{
	int		return_code;
	int		backup_fd;
	pid_t	pid;
	int		p_fd[2];

	if (pre_process)
	{
		backup_fd = dup(STDIN_FILENO);
		take_input_in_child(node);
		close(STDIN_FILENO);
		init_signal();
		dup2(backup_fd, STDIN_FILENO);
		close(backup_fd);
		if (g_is_signal_received == 1)
			return (EXIT_FAILURE);
		return (traverse_ast_pre_process(node->left));
	}
	if (node->left == NULL)
		return (EXIT_SUCCESS);
	if (pipe(p_fd) == -1)
		error_exit("pipe", strerror(errno), 2);
	pid = write_heredoc_input_to_pipe(node->arg[0], p_fd);
	close(p_fd[1]);
	return_code = create_redir(node, p_fd[0], STDIN_FILENO);
	return (waitpid(pid, NULL, 0), return_code);
}
