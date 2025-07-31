/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_quote_utils.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/30 12:48:44 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/31 18:03:04 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int loop_to_next_qoute(char *str, bool *is_split, char qoute)
{
	int i;

	i = 0;
	if (str[i] != '"' && str[i] != '\'')
	{
		while (str[i] != '\0' && str[i] != '"' && str[i] != '\'')
			i++;
		*is_split = true;
	}
	else
	{
		if (str[++i] == qoute)
			return (++i);
		while (str[i] != qoute)
			i++;
		*is_split = true;
		i++;
	}
	return (i);
}

// Splits the input string at the next quote.
// If 'char **output' is not NULL, it copies the substring into 'output'.
// char **output has to be properly allocated
static int split_by_qoute_helper(char **output, char *input, int *split_count,
								 bool *is_quoted, t_gc_context context)
{
	bool is_split;
	int strlen;

	is_split = false;
	if (*input == '\'' || *input == '"')
		*is_quoted = true;
	strlen = loop_to_next_qoute(input, &is_split, *input);
	if (output != NULL && is_split)
		output[*split_count] = ft_substr(input, 0, strlen, context);
	if (is_split)
		++(*split_count);
	return (strlen);
}

// Splits the input string at "" and '' quotes.
// Only the same type of quote can close a quote substring.
// Quotes without content, like "", will be ignored.
// If there are no "" in the input string, the function will simply return
// the input string as a char**.
char **split_by_qoute(char *input, bool *is_quoted, t_gc_context context)
{
	int i;
	int split_count;
	char **output;

	*is_quoted = false;
	i = 0;
	split_count = 0;
	while (input[i] != '\0')
		i += split_by_qoute_helper(NULL, &input[i], &split_count, is_quoted, context);
	output = gc_malloc(((split_count + 1) * sizeof(char *)), context);
	i = 0;
	split_count = 0;
	while (input[i] != '\0')
		i += split_by_qoute_helper(output, &input[i], &split_count, is_quoted, context);
	output[split_count] = NULL;
	return (output);
}
