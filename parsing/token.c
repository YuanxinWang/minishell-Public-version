/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yuawang <yuawang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 19:42:15 by yuanxin           #+#    #+#             */
/*   Updated: 2025/07/26 19:26:24 by yuawang          ###   ########.fr       */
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
			type = APPEND;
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
void	str_to_struct(t_token *token_arg, t_list *arg)
{
	token_arg->type = judge_type((char *)(arg->content));
	token_arg->content = ft_strdup((char *)arg->content, TOKEN);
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
	token_arg = gc_malloc(sizeof(t_token) * (count + 1), TOKEN);
	i = 0;
	current = *arg;
	while (current)
	{
		str_to_struct(&(token_arg[i]), current);
		current = current->next;
		i++;
	}
	token_arg[i].type = WORD;
	token_arg[i].content = NULL;
	gc_free_context(PARSING);
	return (token_arg);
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
// 	{
// 		printf("Error splitting input\n");
// 		return (1);
// 	}
// 	token = token_argument(&result);
// 	i = 0;
// 	while (token[i].content != NULL)
// 	{
// 		printf("Token %d: Type = %d, Content = %s\n",
// 			i, token[i].type, token[i].content);
// 		i++;
// 	}
// 	gc_free_all();
// 	return (0);
// }
