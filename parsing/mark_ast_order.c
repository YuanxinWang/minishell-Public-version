/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mark_ast_order.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yuawang <yuawang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 19:18:36 by yuawang           #+#    #+#             */
/*   Updated: 2025/07/28 18:42:12 by yuawang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	handle_rdrct(t_token *arg, int i, int end_idx, int *count)
{
	arg[i].prio = *count;
	if (i + 1 == end_idx)
		return (syntax_error(arg[i + 1].content), 0);
	arg[i + 1].prio = *count;
	(*count)++;
	return (1);
}

int	rect_to_right(t_token *arg, int beg_idx, int end_idx, int count_right)
{
	int	i;

	i = end_idx - 1;
	while (i > beg_idx)
	{
		if (is_rdrct(arg[i].type))
		{
			if (!handle_rdrct(arg, i, end_idx, &count_right))
				return (0);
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

int	case_pipe(t_token *arg, int end_idx, int count)
{
	int	i;

	i = end_idx - 1;
	while (i >= 0)
	{
		if (arg[i].type == PIPE_TOKEN)
		{
			arg[i].prio = count;
			count++;
			if (!order_the_tree(arg, i, count))
				return (ERROR_CASE);
			if (!rect_to_right(arg, i, end_idx, count))
				return (ERROR_CASE);
			return (FOUND);
		}
		i--;
	}
	return (NOT_FOUND);
}

int	case_rdrct(t_token *arg, int end_idx, int count)
{
	int	i;

	i = end_idx - 1;
	while (i >= 0)
	{
		if (is_rdrct(arg[i].type))
		{
			if (!handle_rdrct(arg, i, end_idx, &count))
				return (ERROR_CASE);
			if (!order_the_tree(arg, i, count))
				return (ERROR_CASE);
			return (FOUND);
		}
		else
			arg[i].prio = -1;
		i--;
	}
	return (NOT_FOUND);
}

// find the top of current chain session, return the idx
// loop - from the returned idx until the end/beginning of the chain session
int	order_the_tree(t_token *arg, int end_idx, int count)
{
	int	search_result;

	search_result = case_pipe(arg, end_idx, count);
	if (search_result == ERROR_CASE)
		return (0);
	else if (search_result == FOUND)
		return (1);
	search_result = case_rdrct(arg, end_idx, count);
	if (search_result == ERROR_CASE)
		return (0);
	else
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
// 	t_token	*token;
// 	int		i;

// 	input = take_user_input("Please input: ");
// 	result = split_input(&input);
// 	if (!result)
// 		return (printf("Error splitting input\n"), 1);
// 	token = token_argument(&result);
// 	if (!order_the_tree(token, count_in_main(token), 0))
// 		return (printf("Error ordering the tree\n"), 1);
// 	i = 0;
// 	while (token[i].content != NULL)
// 	{
// 		printf("Token %d: Type = %d, Prio = %d, Content = %s\n",
// 			i, token[i].type, token[i].prio, token[i].content);
// 		i++;
// 	}
// 	return (gc_free_all(), 0);
// }

// < server.log grep "ERROR" | sort | uniq > errors_sorted.txt