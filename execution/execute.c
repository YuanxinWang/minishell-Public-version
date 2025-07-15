/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 17:59:38 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/15 20:43:26 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void create_pipe(t_sh_prompt *node)
{
	int		p_fd[2];

	if (pipe(p_fd) == -1)
		print_error("pipe", strerror(errno), 1);
	node->left->fd_in = node->fd_in;
	node->left->fd_out = p_fd[1];
	node->left->p_fd_to_close = p_fd[0];
	node->right->fd_in = p_fd[0];
	node->right->fd_out = node->fd_out;
	node->right->p_fd_to_close = p_fd[1];
}

void	exec_node(t_global *global, t_sh_prompt *node)
{
	if (node->type == INPUT_REDIR)
		printf("<\n");
	if (node->type == OUTPUT_REDIR)
		printf(">\n");
	if (node->type == APPEND_REDIR)
		printf(">>\n");
	if (node->type == HERE_DOC)
		printf("<<\n");
	if (node->type == PIPE)
		create_pipe(node);
	if (node->type == COMMAND)
		exec_cmd(global, node);
}

// Travel recursively through the shell prompt tree
void traverse_ast(t_global *global, t_sh_prompt *root)
{
	if (root == NULL)
		return ;
	exec_node(global, root);
	traverse_ast(global, root->left);
	traverse_ast(global, root->right);
}

void	execute(t_global *global, t_sh_prompt *sh_promt)
{
	traverse_ast(global, sh_promt);
}
