/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_heredoc.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/29 16:08:01 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/29 17:42:52 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	create_redir(t_global *global, t_sh_prompt *node, int src_fd,
	int dst_fd)
{
int	backup_fd;
int	return_code;

backup_fd = dup(dst_fd);
if (backup_fd == -1)
{
	return (print_error(node->left->arg[0], strerror(errno), 1), 1);
}
dup2(src_fd, dst_fd);
close(src_fd);
return_code = traverse_ast(global, node->left);
dup2(backup_fd, dst_fd);
close(backup_fd);
return (return_code);
}

static bool	is_delimiter(char *delimiter)
{
	(void)delimiter;
	return true;
}


// ToDo: readline error handeling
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
			return (gc_free_context(CREATE_HEREDOC), NULL);
		if (is_delimiter(delimiter) == true)
			return(free(line), heredoc_input);
		tmp = ft_strjoin(line, "\n", CREATE_HEREDOC);
		free(line);
		tmp2 = heredoc_input;
		if (heredoc_input == NULL)
			heredoc_input = "";
		heredoc_input = ft_strjoin(heredoc_input, tmp, CREATE_HEREDOC);
		gc_free(tmp);
		gc_free(tmp2);
	}
	return (heredoc_input);
}

static pid_t	write_heredoc_input_to_pipe(char	*user_input, int *p_fd)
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

// ToDo: check whot to do if a pipe fials (exit or return)?
int	create_heredoc(t_global *global, t_sh_prompt *node)
{
	char	*heredoc_input;
	int		return_code;
	pid_t	pid;
	int		p_fd[2];

	heredoc_input = take_heredoc_input(node->arg[0]);	
	if (heredoc_input == NULL)
		return (EXIT_FAILURE);
	if (pipe(p_fd) == -1)
		print_error("pipe", strerror(errno), 1);
	pid = write_heredoc_input_to_pipe(heredoc_input, p_fd);
	gc_free_context(CREATE_HEREDOC);
	close(p_fd[1]);
	return_code = create_redir(global, node, p_fd[0], STDIN_FILENO);
	waitpid(pid, NULL, 0);
	return (return_code);
}
