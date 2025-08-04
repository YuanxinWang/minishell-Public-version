/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 17:59:38 by mausperg          #+#    #+#             */
/*   Updated: 2025/08/04 10:46:27 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

// Travel recursively through the shell prompt tree
int	traverse_ast(t_sh_prompt *node)
{
	int		exit_code;
	bool	is_quoted;

	exit_code = 0;
	if (node == NULL)
		return (0);
	is_quoted = false;
	expand_arg(&(node->arg), &is_quoted, AST);
	if ((node->arg == NULL || node->arg[0] == NULL) && node->type != PIPE)
		return (EXIT_SUCCESS);
	if (node->type == INPUT_REDIR)
		exit_code = create_input_redir(node);
	if (node->type == OUTPUT_REDIR)
		exit_code = create_output_redir(node);
	if (node->type == APPEND_REDIR)
		exit_code = create_append_redir(node);
	if (node->type == HERE_DOC)
		exit_code = create_heredoc(node, is_quoted);
	if (node->type == PIPE)
		exit_code = create_pipe(node);
	if (node->type == COMMAND && is_builtin(node))
		exit_code = exec_builtin(node);
	if (node->type == COMMAND && !is_builtin(node))
		exit_code = exec_cmd(node);
	return (exit_code);
}

//printf("Exit Code: %d\n", global->exit_code);
void	execute(t_sh_prompt *sh_promt)
{
	global_holder()->is_child = false;
	global_holder()->exit_code = traverse_ast(sh_promt);
}
