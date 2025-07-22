/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yuawang <yuawang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 19:42:15 by yuanxin           #+#    #+#             */
/*   Updated: 2025/07/21 18:12:28 by yuawang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	judge_type(char *s)
{
	int				len;
	t_token_type	type;

	len = ft_strlen(s);
	if (s[0] == '|')
		type = PIPE_TOKEN;
	else if (s[0] == '>')
	{
		if (len == 1)
			type = REDIRECT_OUT;
		else
			type = APPEND_REDIR;
	}
	else if (s[0] == '<')
	{
		if (len == 1)
			type = REDIRECT_IN;
		else
			type = HERE_DOC_TOKEN;
	}
	else
		type = WORD;
	return (type);
}

// transform arg_list into token_struct
int	str_to_struct(t_token *token_arg, t_list *arg)
{
	token_arg->token_type = judge_type((char *)(arg->content));
	token_arg->content = ft_strdup((char *)arg->content);
	if (!token_arg->content)
	{
		return (0); // TODO: clean exit
	}
	return (1);
}

int	count_argument(t_list *arg)
{
	int		count;

	count = 0;
	while (arg)
	{
		count++;
		arg = arg->next;
	}
	return (count);
}

t_token	*token_argument(t_list **arg)
{
	int		count;
	int		i;
	t_token	*token_arg;
	t_list	*current;

	count = count_argument(*arg);
	token_arg = malloc(sizeof(t_token) * (count + 1));
	if (!token_arg)
		return (ft_lstclear(arg, free), NULL);
	i = 0;
	current = *arg;
	while (current)
	{
		if (!str_to_struct(&(token_arg[i]), current))
			return (NULL); // TODO: clean exit
		current = current->next;
		i++;
	}
	token_arg[i].token_type = WORD;
	token_arg[i].content = NULL;
	ft_lstclear(arg, free);
	if (token_arg[0].token_type != WORD)
		exit(EXIT_FAILURE); // TODO: clean exit, reason: starting without command
	return (token_arg);
}
