/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_tree.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yuawang <yuawang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 11:44:51 by yuawang           #+#    #+#             */
/*   Updated: 2025/07/21 18:34:32 by yuawang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

// malloc a struct to record the count of all token counts, return pointer
t_type_count	*count_type(t_token *arg)
{
	t_type_count	*type_count;
	int				i;

	type_count = malloc(sizeof(t_type_count));
	if (!type_count)
		return (NULL); // TODO: clean exit
	type_count->pipe_count = 0;
	type_count->in_rdrct_count = 0;
	type_count->out_rdrct_count = 0;
	type_count->apd_rdrct_count = 0;
	type_count->here_doc_count = 0;
	type_count->all_count = 0;
	i = 0;
	while (arg[i].content)
	{
		if (arg[i].token_type == PIPE_TOKEN)
			type_count->pipe_count++;
		else if (arg[i].token_type == REDIRECT_IN)
			type_count->in_rdrct_count++;
		else if (arg[i].token_type == REDIRECT_OUT)
			type_count->out_rdrct_count++;
		else if (arg[i].token_type == APPEND_REDIR)
			type_count->apd_rdrct_count++;
		else if (arg[i].token_type == HERE_DOC_TOKEN)
			type_count->here_doc_count++;
		i++;
	}
	type_count->all_count = i;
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
	array = malloc(sizeof(t_sh_prompt) * (count + 1));
	if (!array)
	{
		free(type_count);
		return (NULL); // TODO: clean exit
	}
	return (free(type_count), array);
}

// find the top of current chain, return the idx
// return -1 if the chain is empty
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
	t_sh_prompt	*tree;
	int			i;

	i = 0;
	idx = find_tree_top(arg, end_idx);
	tree = malloc(sizeof(t_sh_prompt));
	if (!tree)
		return (NULL);
		// TODO: clean exit
	tree->type = arg[idx].token_type;
	if (tree->type != WORD)
	{
		tree->arg = malloc(sizeof(char *) * (end_idx - (idx + 1) + 1));
		if (!tree->arg)
			return (NULL);
			// TODO: clean exit
		while (i < (end_idx - (idx + 1)))
		{
			tree->arg[i] = arg[i + (idx + 1)].content;
			i++;
		}
		tree->arg[i] = NULL;
	}
	else
	{
		tree->arg = malloc(sizeof(char *) * (end_idx - idx + 1));
		if (!tree->arg)
			return (NULL);
			// TODO: clean exit
		while (i < (end_idx - idx))
		{
			tree->arg[i] = ft_strdup(arg[i + idx].content);
			if (!tree->arg[i])
				return (NULL);
				// TODO: clean exit
			i++;
		}
		tree->arg[i] = NULL;
	}
	if (idx > 0)
		build_tree(arg, array, idx, count);
	(*array)[*count] = *tree;
	(*count)++;
	free(tree);
	// maybe free tokcen arry;
	return (array);
}

