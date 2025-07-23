/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_tree.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yuawang <yuawang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 11:44:51 by yuawang           #+#    #+#             */
/*   Updated: 2025/07/23 20:06:58 by yuawang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

// malloc a struct to record the count of all token counts, return pointer
t_type_count	*count_type(t_token *arg)
{
	t_type_count	*type_count;

	type_count = gc_malloc(sizeof(t_type_count), TOKEN);
	type_count->pipe_count = 0;
	type_count->in_rdrct_count = 0;
	type_count->out_rdrct_count = 0;
	type_count->apd_rdrct_count = 0;
	type_count->here_doc_count = 0;
	type_count->all_count = 0;
	while (arg[type_count->all_count].content)
	{
		if (arg[type_count->all_count].type == PIPE_TOKEN)
			type_count->pipe_count++;
		else if (arg[type_count->all_count].type == REDIRECT_IN)
			type_count->in_rdrct_count++;
		else if (arg[type_count->all_count].type == REDIRECT_OUT)
			type_count->out_rdrct_count++;
		else if (arg[type_count->all_count].type == APPEND_REDIR)
			type_count->apd_rdrct_count++;
		else if (arg[type_count->all_count].type == HERE_DOC_TOKEN)
			type_count->here_doc_count++;
		(type_count->all_count)++;
	}
	return (type_count);
}

// malloc an array of t_token, the size is the total number of sections
// counting from left
t_sh_prompt	*help_array(t_token *arg)
{
	t_type_count	*type_count;
	t_sh_prompt		*array;
	int				count;

	type_count = count_type(arg);
	count = type_count->pipe_count + type_count->in_rdrct_count
		+ type_count->out_rdrct_count + type_count->apd_rdrct_count
		+ type_count->here_doc_count;
	array = gc_malloc(sizeof(t_sh_prompt) * (count + 1), TOKEN);
	return (free(type_count), array);
}

// find the top of current chain, return the idx
// TODO: return -1 if the chain is empty
int	find_tree_top(t_token *arg, int end_idx)
{
	int				count;
	int				i;

	count = 0;
	i = end_idx - 1;
	while (i >= 0)
	{
		if (arg[i].token_type == PIPE_TOKEN)
			return (i);
		i--;
	}
	i = end_idx - 1;
	while (i >= 0)
	{
		if (arg[i].token_type == REDIRECT_IN
			|| arg[i].token_type == REDIRECT_OUT
			|| arg[i].token_type == APPEND_REDIR
			|| arg[i].token_type == HERE_DOC_TOKEN)
			return (i);
		i--;
	}
	return (0);
}

// let's say I have already malloced the tree struct
// count start with 0
t_sh_prompt	**build_tree(t_token *arg, t_sh_prompt **array, int end_idx, int *count)
{
	int			idx;
	t_sh_prompt	*tree_top;
	int			i;

	i = 0;
	idx = find_tree_top(arg, end_idx);
	tree_top = gc_malloc(sizeof(t_sh_prompt), TOKEN);
	tree_top->type = arg[idx].token_type;
	if (tree_top->type != WORD)
	{
		tree_top->arg = gc_malloc(sizeof(char *) * (end_idx - idx), TOKEN);
		while (i < (end_idx - (idx + 1)))
		{
			tree_top->arg[i] = arg[i + (idx + 1)].content;
			i++;
		}
		tree_top->arg[i] = NULL;
	}
	else
	{
		tree_top->arg = gc_malloc(sizeof(char *) * (end_idx - idx + 1), TOKEN);
		while (i < (end_idx - idx))
		{
			tree_top->arg[i] = ft_strdup(arg[i + idx].content, AST);
			i++;
		}
		tree_top->arg[i] = NULL;
	}
	if (idx > 0)
		build_tree(arg, array, idx, count);
	(*array)[*count] = *tree_top;
	(*count)++;
	free(tree_top);
	// maybe free token arry;
	return (array);
}

