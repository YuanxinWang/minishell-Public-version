/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_ast.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yuawang <yuawang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 12:55:52 by yuawang           #+#    #+#             */
/*   Updated: 2025/07/28 16:08:18 by yuawang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	build_right(t_token *arg, t_sh_prompt *prompt, int priority, t_idx idx)
{
	int	i;
	int	count;

	i = idx.j;
}

// norminette reason, using t_idx where idx.i is beg_idx and idx.j is end_idx
int	build_ast(t_token *arg, t_sh_prompt *prompt, int priority, t_idx idx)
{
	int	i;
	int	count;
	int tmp;
	int search_result;

	i = idx.j - 1;
	while (i >= idx.i)
	{
		if (arg[i].prio == priority)
		{
			prompt->type = arg[i].type;
			if (prompt->type == PIPE_TOKEN)
			{
				prompt->arg = gc_malloc(sizeof(char *), AST);
				prompt->arg[0] = NULL;
			}
			else if (is_rdrct(prompt->type))
			{
				prompt->type = arg[i].type;
				prompt->arg = gc_malloc(2 * sizeof(char *), AST);
				prompt->arg[0] = arg[i + 1].content;
				prompt->arg[1] = NULL;
			}
			else
			{
				i--;
				continue ;
			}
			tmp = idx.j;
			idx.j = i;
			prompt->left = gc_malloc(sizeof(t_sh_prompt), AST);
			search_result = build_ast(arg, prompt->left, priority + 1, idx);
			if (search_result == ERROR_CASE)
				return (ERROR_CASE);
			else if (search_result == NOT_FOUND)
				prompt->left = NULL;
			idx.i = i + 1;
			if (idx.i == tmp)
				return (syntax_error(arg[tmp].content), ERROR_CASE);
			if (is_rdrct(prompt->type))
				idx.i++;
			idx.j = tmp;
			if (build_right(arg, prompt->right, priority + 1, idx))
			// build right
			return (FOUND);
		}
		i--;
	}
	i = idx.i;
	count = 0;
	while (i < idx.j)
	{
		if (arg[i].prio == -1)
			count++;
		i++;
	}
	if (!count)
		return (NOT_FOUND);
	prompt->type = COMMAND;
	prompt->arg = gc_malloc((count + 1) * sizeof(char *), AST);
	i = 0;
	while (idx.i < idx.j)
	{
		if (arg[idx.i].prio == -1)
		{
			prompt->arg[i] = arg[idx.i].content;
			i++;
		}
		idx.i++;
	}
	prompt->arg[count] = NULL;
	prompt->left = NULL;
	prompt->right = NULL;
	return (FOUND);
}


malloc prompt
idx.i = 0;
idx.j = count_in_main(arg);
build_ast(arg, &prompt, 0, idx)