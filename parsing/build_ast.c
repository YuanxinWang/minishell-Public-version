/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_ast.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yuawang <yuawang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 19:18:36 by yuawang           #+#    #+#             */
/*   Updated: 2025/07/25 17:04:22 by yuawang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	rect_to_right(t_token *arg, int beg_idx, int end_idx, int count_right)
{
	int	i;

	i = end_idx - 1;
	while (i > beg_idx)
	{
		if (arg[i].type == REDIRECT_IN
			|| arg[i].type == REDIRECT_OUT
			|| arg[i].type == APPEND
			|| arg[i].type == HERE_DOC_TOKEN)
		{
			arg[i].prio = count_right;
			if (i + 1 == end_idx)
				return (syntax_error(arg[i + 1].content), 0);
			arg[i + 1].prio = count_right;
			count_right++;
			if (!rect_to_right(arg, beg_idx, i, count_right))
				return (0);
			return (1);
		}
		else
			arg[i].prio = -1;
		i--;
	}
	return (1);
}

// find the top of current chain, return the idx
// TODO: return -1 if the chain is empty
int	order_the_tree(t_token *arg, int end_idx, int count)
{
	int			i;

	i = end_idx - 1;
	while (i >= 0)
	{
		if (arg[i].type == PIPE_TOKEN)
		{
			arg[i].prio = count;
			count++;
			if (!order_the_tree(arg, i, count))
				return (0);
			if (!rect_to_right(arg, i, end_idx, count))
				return (0);
			return (1);
		}
		i--;
	}
	i = end_idx - 1;
	while (i >= 0)
	{
		if (arg[i].type == REDIRECT_IN
			|| arg[i].type == REDIRECT_OUT
			|| arg[i].type == APPEND
			|| arg[i].type == HERE_DOC_TOKEN)
		{
			arg[i].prio = count;
			if (i + 1 == end_idx)
				return (syntax_error(arg[i + 1].content), 0);
			arg[i + 1].prio = count;
			count++;
			if (!order_the_tree(arg, i, count))
				return (0);
			return (1);
		}
		else
			arg[i].prio = -1;
		i--;
	}
	return (1);
}

int	count_in_main(t_token *arg)
{
	int		count;

	count = 0;
	while (arg[count].content != NULL)
		count++;
	return (count);
}

// int	main(void)
// {
// 	char	*input;
// 	t_list	*result;
// 	t_token *token;

// 	input = take_user_input("Please input: ");
// 	result = split_input(&input);
// 	if (!result)
// 	{
// 		printf("Error splitting input\n");
// 		return (1);
// 	}
// 	token = token_argument(&result);
// 	int count = 0;
// 	if (!order_the_tree(token, count_in_main(token), count))
// 	{
// 		printf("Error ordering the tree\n");
// 		return (1);
// 	}
// 	int i = 0;
// 	while (token[i].content != NULL)
// 	{
// 		printf("Token %d: Type = %d, Prio = %d, Content = %s\n", i, token[i].type, token[i].prio, token[i].content);
// 		i++;
// 	}
// 	gc_free_all();
// 	return (0);
// }
