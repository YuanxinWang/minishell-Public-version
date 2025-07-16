/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_input.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yuawang <yuawang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 15:10:22 by yuawang           #+#    #+#             */
/*   Updated: 2025/07/16 12:03:48 by yuawang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "../minishell.h"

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

bool	ft_isspace(char c)
{
	return (c == ' ' || (c >= 9 && c <= 13));
}

int	add_to_inputlist(t_list **head, char **line, int start, int len)
{
	char	*argm;
	t_list	*new;

	argm = ft_substr(*line, start, len);
	if (!argm)
	{
		ft_lstclear(head, free);
		free(*line);
		return (0);
	}
	new = ft_lstnew(argm);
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

// give double char pointer becasue we need to free it after using
// split by white space; >; | and so on when not inside an open quote
// note: quote will not separeate the argument. test with bash:
// echo"Hello" -> echoHello: command not found. If separated by quote,
// will become two arguments instead and not fail here.
t_list	*split_input(char **line)
{
	int		i;
	int		j;
	int		quote_flag;
	char	quote_type;
	t_list	*head;

	quote_flag = 0;
	i = -1;
	head = NULL;
	while ((*line)[++i])
	{
		if (ft_isspace((*line)[i]))
			continue ;
		j = i;
		while ((*line)[j])
		{
			track_quote_status(&quote_flag, &quote_type, (*line)[j], &j);
			if (!(*line)[j])
				break ;
			if (ft_isspace((*line)[j]) && !(quote_flag % 2)
				&& !ft_isspace((*line)[j - 1]))
			{
				if (!add_to_inputlist(&head, line, i, j - i))
					return (NULL);
				i = j;
				break ;
			}
			if (((*line)[j] == '>' || (*line)[j] == '<') && !(quote_flag % 2))
			{
				if ((*line)[j + 1] == (*line)[j])
				{
					if (!ft_isspace((*line)[j - 1]) && (*line)[j - 1] != '>'
					&& (*line)[j - 1] != '<' && (*line)[j - 1] != '|')
					{
						if (!add_to_inputlist(&head, line, i, j - i))
							return (NULL);
					}
					if (!add_to_inputlist(&head, line, j, 2))
						return (NULL);
					j++;
				}
				else
				{
					if (!ft_isspace((*line)[j - 1]) && (*line)[j - 1] != '>'
						&& (*line)[j - 1] != '<' && (*line)[j - 1] != '|')
					{
						if (!add_to_inputlist(&head, line, i, j - i))
							return (NULL);
					}
					if (!add_to_inputlist(&head, line, j, 1))
						return (NULL);
				}
				i = j;
				break ;
			}
			if ((*line)[j] == '|' && !(quote_flag % 2))
			{
				if (!ft_isspace((*line)[j - 1]) && (*line)[j - 1] != '>'
				&& (*line)[j - 1] != '<' && (*line)[j - 1] != '|')
				{
					if (!add_to_inputlist(&head, line, i, j - i))
						return (NULL);
				}
				if (!add_to_inputlist(&head, line, j, 1))
					return (NULL);
				i = j;
				break ;
			}
			j++;
		}
		if (!(*line)[j])
		{
			if (!add_to_inputlist(&head, line, i, j - i))
				return (NULL);
			return (head);
		}
	}
	return (head);
}

int	main(void)
{
	char	*input = "echo '\"h\"'ello >>>><||<<|>|||< bye|ke'vin'";
	t_list	*result;

	result = split_input(&input);
	if (!result)
	{
		printf("Error splitting input\n");
		return (1);
	}

	t_list	*tmp = result;
	while (tmp)
	{
		printf("%s\n", (char *)tmp->content);
		tmp = tmp->next;
	}

	ft_lstclear(&result, free);
	return (0);
}
