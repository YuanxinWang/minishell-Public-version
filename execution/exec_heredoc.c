/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_heredoc.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/29 16:08:01 by mausperg          #+#    #+#             */
/*   Updated: 2025/08/07 16:08:17 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static bool remove_qouts(char *str)
{
	int i;
	int j;
	bool is_qouted;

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

// ToDo: readline error handeling
// ToDo: eigenes malloc context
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
			return (gc_free_context(CREATE_HEREDOC), heredoc_input);
		if (ft_strncmp(delimiter, line, ft_strlen(delimiter) + 1) == 0)
			return (free(line), heredoc_input);
		tmp = ft_strjoin(line, "\n", CREATE_HEREDOC);
		free(line);
		tmp2 = heredoc_input;
		if (heredoc_input == NULL)
			heredoc_input = "";
		heredoc_input = ft_strjoin(heredoc_input, tmp, CREATE_HEREDOC);
		gc_free(tmp);
		gc_free(tmp2);
	}
}

static void take_input_in_child(t_sh_prompt *node)
{
	bool	is_qouted;
	char	*heredoc_input;

	heredoc_signal();
	is_qouted = remove_qouts(node->arg[0]);
	heredoc_input = take_heredoc_input(node->arg[0]);
	if (heredoc_input == NULL)
	{
		node->arg[0] = NULL;
		clean_exit (EXIT_SUCCESS);
	}
	if (!is_qouted)
		heredoc_input = expand_env(heredoc_input, CREATE_HEREDOC);
	node->arg[0] = heredoc_input;
	clean_exit (traverse_ast_pre_process(node->left));
}

static pid_t	write_heredoc_input_to_pipe(char *user_input, int *p_fd)
{
	pid_t	pid;

	pid = fork();
	if (pid < 0)
		error_exit("fork", strerror(errno), 1);
	if (pid == 0)
	{
		heredoc_signal();
		close(p_fd[0]);
		ft_putstr_fd(user_input, p_fd[1]);
		close(p_fd[1]);
		clean_exit(0);
	}
	return (pid);
}

// ToDo: fix memeory leaks
// ToDo: check whot to do if a pipe fials (exit or return)?
int	create_heredoc(t_sh_prompt *node, bool pre_process)
{
	int		return_code;
	int		status;
	pid_t	pid;
	int		p_fd[2];

	if (pre_process)
	{
		signal_ignore();
		pid = fork();
		if (pid < 0)
			error_exit("fork", strerror(errno), 1);
		if (pid == 0)
			take_input_in_child(node);
		waitpid(pid, &status, 0);
		init_signal();
		return (WEXITSTATUS(status));
	}
	if (pipe(p_fd) == -1)
		print_error("pipe", strerror(errno));
	pid = write_heredoc_input_to_pipe(node->arg[0], p_fd);
	gc_free_context(CREATE_HEREDOC);
	close(p_fd[1]);
	return_code = create_redir(node, p_fd[0], STDIN_FILENO);
	return (waitpid(pid, NULL, 0), return_code);
}
