/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 17:59:38 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/29 16:42:55 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

// Travel recursively through the shell prompt tree
int	traverse_ast(t_global *global, t_sh_prompt *node)
{
	int	exit_code;

	exit_code = 0;
	if (node == NULL)
		return (0);
	if (node->type == INPUT_REDIR)
		exit_code = create_input_redir(global, node);
	if (node->type == OUTPUT_REDIR)
		exit_code = create_output_redir(global, node);
	if (node->type == APPEND_REDIR)
		exit_code = create_append_redir(global, node);
	if (node->type == HERE_DOC)
		exit_code = create_heredoc(global, node);
	if (node->type == PIPE)
		exit_code = create_pipe(global, node);
	if (node->type == COMMAND)
	{
		if (is_builtin(node))
			exit_code = exec_builtin(global, node);
		else
			exit_code = exec_cmd(global, node);
	}
	return (exit_code);
}

void	execute(t_global *global, t_sh_prompt *sh_promt)
{
	global->is_child = false;
	global->exit_code = traverse_ast(global, sh_promt);
	//printf("Exit Code: %d\n", global->exit_code);
}
