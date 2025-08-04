/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_redir.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yuawang <yuawang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 13:47:30 by mausperg          #+#    #+#             */
/*   Updated: 2025/08/04 11:43:11 by yuawang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static bool	skip(t_sh_prompt *node)
{
	if (global_holder()->skip_redir_in && node->type == INPUT_REDIR)
		return (true);
	if (global_holder()->skip_redir_out && (node->type == OUTPUT_REDIR
			|| node->type == APPEND_REDIR))
		return (true);
	return (false);
}

int	create_redir(t_sh_prompt *node, int src_fd, int dst_fd)
{
	int	backup_fd;
	int	return_code;

	if (skip(node))
	{
		close(src_fd);
		return (traverse_ast(node->left));
	}
	backup_fd = dup(dst_fd);
	if (backup_fd == -1)
	{
		return (print_error(node->left->arg[0], strerror(errno), 1), 1);
	}
	dup2(src_fd, dst_fd);
	close(src_fd);
	if (node->type == OUTPUT_REDIR || node->type == APPEND_REDIR)
		global_holder()->skip_redir_out = true;
	if (node->type == INPUT_REDIR)
		global_holder()->skip_redir_in = true;
	return_code = traverse_ast(node->left);
	global_holder()->skip_redir_out = false;
	global_holder()->skip_redir_in = false;
	dup2(backup_fd, dst_fd);
	close(backup_fd);
	return (return_code);
}

int	create_input_redir(t_sh_prompt *node)
{
	int	fd;

	fd = open(node->arg[0], O_RDONLY);
	if (fd == -1)
	{
		return (print_error(node->left->arg[0], strerror(errno), 1), 1);
	}
	return (create_redir(node, fd, STDIN_FILENO));
}

int	create_output_redir(t_sh_prompt *node)
{
	int	fd;

	fd = open(node->arg[0], O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd == -1)
	{
		return (print_error(node->left->arg[0], strerror(errno), 1), 1);
	}
	return (create_redir(node, fd, STDOUT_FILENO));
}

int	create_append_redir(t_sh_prompt *node)
{
	int	fd;

	fd = open(node->arg[0], O_WRONLY | O_CREAT | O_APPEND, 0644);
	if (fd == -1)
	{
		return (print_error(node->left->arg[0], strerror(errno), 1), 1);
	}
	return (create_redir(node, fd, STDOUT_FILENO));
}
