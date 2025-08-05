/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast_build_sections.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yuawang <yuawang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/29 16:58:16 by yuawang           #+#    #+#             */
/*   Updated: 2025/08/04 18:33:45 by yuawang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	ast_hdl_pipe_right(t_token *arg, t_sh_prompt **prompt, int prio, t_idx idx)
{
	int	search_result;

	if (idx.i == idx.j)
		return (syntax_error(arg[idx.j].content), ERROR_CASE);
	(*prompt)->right = gc_malloc(sizeof(t_sh_prompt), AST);
	search_result = build_right(arg, (*prompt)->right, prio + 1, idx);
	if (search_result == ERROR_CASE)
		return (ERROR_CASE);
	else if (search_result == NOT_FOUND)
	{
		gc_free((*prompt)->right);
		(*prompt)->right = NULL;
	}
	return (FOUND);
}

void	ast_hdl_rdrct(t_token *arg, t_sh_prompt **prompt, int i)
{
	(*prompt)->type = (t_operator)arg[i].type;
	(*prompt)->arg = gc_malloc(2 * sizeof(char *), AST);
	(*prompt)->arg[0] = ft_strdup(arg[i + 1].content, AST);
	(*prompt)->arg[1] = NULL;
	(*prompt)->right = NULL;
}

int	count_command_arg(t_token *arg, t_idx idx)
{
	int	i;
	int	count;

	i = idx.j;
	count = 0;
	while (--i >= 0)
	{
		if (arg[i].prio == -1)
			count++;
		if (arg[i].type == PIPE_TOKEN)
			break ;
	}
	return (count);
}

// int	count_command_arg(t_token *arg, t_idx idx)
// {
// 	int	i;
// 	int	count;

// 	i = idx.i - 1;
// 	count = 0;
// 	while (arg[++i].content != NULL)
// 	{
// 		if (arg[i].prio == -1)
// 			count++;
// 		if (arg[i].type == PIPE_TOKEN)
// 			break ;
// 	}
// 	return (count);
// }

int	ast_hdl_command(t_token *arg, t_sh_prompt **prompt, t_idx idx)
{
	int	i;
	int	count;

	count = count_command_arg(arg, idx);
	if (!count)
		return (NOT_FOUND);
	(*prompt)->type = COMMAND;
	(*prompt)->arg = gc_malloc((count + 1) * sizeof(char *), AST);
	while (idx.i > 0)
	{
		if (arg[idx.i].type == PIPE_TOKEN)
		{
			if (idx.i == idx.j)
			{
				idx.i--;
				continue ;
			}
			idx.i++;
			break ;
		}
		idx.i--;
	}
	i = 0;
	while (idx.i < idx.j && i < count)
	{
		if (arg[idx.i].prio == -1)
		{
			(*prompt)->arg[i] = ft_strdup(arg[idx.i].content, AST);
			i++;
		}
		idx.i++;
	}
	(*prompt)->arg[count] = NULL;
	(*prompt)->left = NULL;
	(*prompt)->right = NULL;
	return (FOUND);
}

// int	ast_hdl_command(t_token *arg, t_sh_prompt **prompt, t_idx idx)
// {
// 	int	i;
// 	int	count;

// 	count = count_command_arg(arg, idx);
// 	if (!count)
// 		return (NOT_FOUND);
// 	(*prompt)->type = COMMAND;
// 	(*prompt)->arg = gc_malloc((count + 1) * sizeof(char *), AST);
// 	i = 0;
// 	while (i < count)
// 	{
// 		if (arg[idx.i].prio == -1)
// 		{
// 			(*prompt)->arg[i] = ft_strdup(arg[idx.i].content, AST);
// 			i++;
// 		}
// 		idx.i++;
// 	}
// 	(*prompt)->arg[count] = NULL;
// 	(*prompt)->left = NULL;
// 	(*prompt)->right = NULL;
// 	return (FOUND);
// }

int	ast_hdl_sections(t_token *arg, t_sh_prompt *prompt, int i)
{
	prompt->type = (t_operator)arg[i].type;
	if (prompt->type == PIPE)
		prompt->arg = NULL;
	else if (is_rdrct(arg[i].type))
		ast_hdl_rdrct(arg, &prompt, i);
	else
		return (0);
	return (1);
}
