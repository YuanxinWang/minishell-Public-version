/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_cases.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yuawang <yuawang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 15:44:49 by yuawang           #+#    #+#             */
/*   Updated: 2025/07/16 17:36:44 by yuawang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

// if there are leftovers before the current split point, take care of them
// return 0 if error
int	split_leftovers(char **line, int *i, int *j, t_list **head)
{
	if (have_leftovers(line, *j))
	{
		if (!add_to_inputlist(head, line, *i, (*j) - (*i)))
			return (0);
	}
	return (1);
}

// return 1 if split by blank, 0 if error, -1 if not split
int	case_split_by_blank(char **line, int *i, int *j, t_list **head)
{
	if (ft_isspace((*line)[*j]) && !ft_isspace((*line)[(*j) - 1]))
	{
		if (!add_to_inputlist(head, line, *i, (*j) - (*i)))
			return (0);
		*i = *j;
		return (1);
	}
	return (-1);
}

// return 1 if split by blank, 0 if error, -1 if not split
int	case_split_by_rdrct(char **line, int *i, int *j, t_list **head)
{
	if ((*line)[*j] == '>' || (*line)[*j] == '<')
	{
		if ((*line)[(*j) + 1] == (*line)[*j])
		{
			if (!split_leftovers(line, i, j, head))
				return (0);
			if (!add_to_inputlist(head, line, *j, 2))
				return (0);
			(*j)++;
		}
		else
		{
			if (!split_leftovers(line, i, j, head))
				return (0);
			if (!add_to_inputlist(head, line, *j, 1))
				return (0);
		}
		*i = *j;
		return (1);
	}
	return (-1);
}

// return 1 if split by blank, 0 if error, -1 if not split
int	case_split_by_pipe(char **line, int *i, int *j, t_list **head)
{
	if ((*line)[*j] == '|')
	{
		if (!split_leftovers(line, i, j, head))
			return (0);
		if (!add_to_inputlist(head, line, *j, 1))
			return (0);
		*i = *j;
		return (1);
	}
	return (-1);
}

// return 1 if split by blank, 0 if error, -1 if nothing happened
int	case_splits(char **line, int *i, int *j, t_list **head)
{
	int	tmp;

	tmp = case_split_by_blank(line, i, j, head);
	if (tmp != -1)
		return (tmp);
	tmp = case_split_by_rdrct(line, i, j, head);
	if (tmp != -1)
		return (tmp);
	tmp = case_split_by_pipe(line, i, j, head);
	if (tmp != -1)
		return (tmp);
	return (-1);
}
