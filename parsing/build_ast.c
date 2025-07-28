/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_ast.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yuawang <yuawang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 12:55:52 by yuawang           #+#    #+#             */
/*   Updated: 2025/07/28 13:34:58 by yuawang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

// norminette reason, using t_idx where idx.i is beg_idx and idx.j is end_idx
int	build_ast(t_token *arg, t_sh_prompt *prompt, int priority, t_idx idx)
{
	int	i;
	int	count;

	i = idx.j - 1;
	while (i >= 0)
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
				prompt->arg = gc_malloc(2 * sizeof(char *), AST);
				prompt->arg[0] = arg[i + 1].content;
				prompt->arg[1] = NULL;
			}
			idx.j = i;
			build_ast(arg, prompt->left, priority + 1, idx);
		}
		i--;
	}
	return (1);
}
