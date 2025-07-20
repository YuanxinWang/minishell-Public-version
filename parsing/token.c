/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yuanxin <yuanxin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 19:42:15 by yuanxin           #+#    #+#             */
/*   Updated: 2025/07/20 21:31:54 by yuanxin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	judge_type(char *s)
{
	int				len;
	t_token_type	type;

	if (!s)
		return (-1);
	len = ft_strlen(s);
	if (s[0] == '|')
		type = PIPE_TOKEN;
	else if (s[0] == '>')
	{
		if (len == 1)
			type == REDIRECT_OUT;
		else
			type == APPEND_REDIR;
	}
	else if (s[0] == '<')
	{
		if (len == 1)
			type == REDIRECT_IN;
		else
			type == HERE_DOC_TOKEN;
	}
	else
		type == WORD;
	return (type);
}

// add token type to each argument list
t_list	*str_to_struct(t_token *token_arg, t_list *arg)
{
	token_arg->token_type = judge_type((char *)(arg->content));
	if (token_arg->token_type == -1)
		return (NULL);
	token_arg->content = (char *)(arg->content);
	arg->content = token_arg;
	return (arg);
}

t_list	*token_argument(t_list *arg)
{
	t_list 	*head;
	t_token	*token_struct;

	head = arg;
	while (arg)
	{
		token_struct = malloc(sizeof(t_token));
		if (!token_struct)
			// TODO: clean exit
		arg = str_to_struct(token_struct, arg);
		if (!arg)
			// TODO: clean exit
		arg = arg->next;
	}
	return (head);
}
