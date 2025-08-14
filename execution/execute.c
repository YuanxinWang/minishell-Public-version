/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 17:59:38 by mausperg          #+#    #+#             */
/*   Updated: 2025/08/11 14:49:53 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

// Travel recursively through the shell prompt tree
int	traverse_ast(t_sh_prompt *node)
{
	if (node == NULL)
		return (0);
	if (node->type == HERE_DOC)
		return (create_heredoc(node, false));
	if (node->type == PIPE)
		return (create_pipe(node));
	expand_arg(&(node->arg), AST);
	if (node->arg[0] == NULL)
		return (0);
	if (node->type == INPUT_REDIR)
		return (create_input_redir(node));
	if (node->type == OUTPUT_REDIR)
		return (create_output_redir(node));
	if (node->type == APPEND_REDIR)
		return (create_append_redir(node));
	if (node->type == COMMAND && is_builtin(node))
		return (exec_builtin(node));
	if (node->type == COMMAND)
		return (exec_cmd(node));
	return (0);
}

int	traverse_ast_pre_process(t_sh_prompt *node)
{
	int	exit_code;

	exit_code = 0;
	if (node == NULL)
		return (EXIT_SUCCESS);
	if (node->type != HERE_DOC)
		exit_code = traverse_ast_pre_process(node->left);
	if (exit_code == EXIT_FAILURE)
		return (EXIT_FAILURE);
	if (node->type == HERE_DOC)
		exit_code = create_heredoc(node, true);
	if (exit_code == EXIT_FAILURE)
		return (EXIT_FAILURE);
	exit_code = traverse_ast_pre_process(node->right);
	return (exit_code);
}

void	execute(t_sh_prompt *sh_promt)
{
	global_holder()->is_child = false;
	if (traverse_ast_pre_process(sh_promt) != 0)
	{
		global_holder()->exit_code = EXIT_FAILURE;
		return ;
	}
	global_holder()->exit_code = traverse_ast(sh_promt);
	gc_free_context(EXEC);
}
