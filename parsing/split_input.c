/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_input.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 15:10:22 by yuawang           #+#    #+#             */
/*   Updated: 2025/07/22 14:40:20 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

/*	bash test:
	echo hello -> hello
	echo "hello" -> hello
	echo"hello" -> echohello: command not found
*/

/*  since we are sure input is not empty, count is at least 1

	quote_flag even, quote closed. odd, open:
	if quote_flag % 2 == 0, meaning the previous quote has been clsoed,
	so this one we are meeting now is starting a new quote round
	-> mark the quote type, and mark quote flag open (change value to odd).
	if quote_flag % 2 != 0, meaning still in the quote session. Only the
	same type of quote can close it.
*/
void	track_quote_status(int *quote_flag, char *quote_type, char c, int *j)
{
	if (c == '"' || c == 39)
	{
		if (!((*quote_flag) % 2))
		{
			*quote_type = c;
			(*quote_flag)++;
			(*j)++;
		}
		else if (*quote_type == c)
		{
			(*quote_flag)++;
			(*j)++;
		}
	}
}

int	add_to_inputlist(t_list **head, char **line, int start, int len)
{
	char	*argm;
	t_list	*new;

	argm = ft_substr(*line, start, len, PARSING);
	if (!argm)
	{
		ft_lstclear(head, free);
		free(*line);
		return (0);
	}
	new = ft_lstnew(argm, PARSING);
	if (!new)
	{
		free(*line);
		free(argm);
		ft_lstclear(head, free);
		return (0);
	}
	ft_lstadd_back(head, new);
	return (1);
}

int	loop_to_break_points(char **line, t_idx *idx, t_quote *quote, t_list **head)
{
	int	tmp;

	while ((*line)[++(idx->j)])
	{
		track_quote_status(&(quote->flag), &(quote->type),
			(*line)[idx->j], &(idx->j));
		if (!(*line)[idx->j])
			break ;
		if (quote->flag % 2)
			continue ;
		tmp = case_splits(line, &(idx->i), &(idx->j), head);
		if (!tmp)
			return (0);
		else if (tmp == 1)
			break ;
	}
	return (1);
}

// give double char pointer becasue we need to free it after using
// split by white space; >; | and so on when not inside an open quote
// note: quote will not separeate the argument. test with bash:
// echo"Hello" -> echoHello: command not found. If separated by quote,
// will become two arguments instead and not fail here.
// norminette reason, use i[2] to store i and j for 2 while loops
t_list	*split_input(char **line)
{
	t_idx	idx;
	t_quote	quote;
	t_list	*head;

	quote.flag = 0;
	idx.i = -1;
	head = NULL;
	while ((*line)[++(idx.i)])
	{
		if (ft_isspace((*line)[idx.i]))
			continue ;
		idx.j = idx.i - 1;
		if (!loop_to_break_points(line, &idx, &quote, &head))
			return (NULL);
		if (!(*line)[idx.j])
		{
			if (!add_to_inputlist(&head, line, idx.i, (idx.j - idx.i)))
				return (NULL);
			free(*line);
			return (head);
		}
	}
	free(*line);
	return (head);
}

// int	main(void)
// {
// 	char	*input;
// 	t_list	*result;
// 	t_list	*tmp;

// 	input = take_user_input("Please input: ");
// 	result = split_input(&input);
// 	if (!result)
// 	{
// 		printf("Error splitting input\n");
// 		return (1);
// 	}
// 	tmp = result;
// 	while (tmp)
// 	{
// 		printf("%s\n", (char *)tmp->content);
// 		tmp = tmp->next;
// 	}
// 	ft_lstclear(&result, free);
// 	return (0);
// }

//  	echo 'hi' '\"h\"'ello >>>>>>>><>>||<<|>|||< bye|ke'vin'