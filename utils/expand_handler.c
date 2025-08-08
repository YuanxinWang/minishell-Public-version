/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_handler.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/30 10:25:30 by mausperg          #+#    #+#             */
/*   Updated: 2025/08/08 11:46:27 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	extract_expandable_substr(char **output, char *input,
		t_gc_context context)
{
	int		strlen;
	char	*tmp;

	strlen = 0;
	*output = NULL;
	if (!(is_env(input)))
	{
		while (!is_env(&input[strlen]) && input[strlen] != '\0')
			strlen++;
		*output = ft_substr(input, 0, strlen, context);
	}
	else if (is_env(input))
	{
		while (ft_isalnum(input[1 + strlen]) || input[1 + strlen] == '_')
			strlen++;
		if (strlen == 0)
			strlen = 1;
		tmp = ft_substr(input, 1, strlen, EXTRACT_EXPANDABLE_SUBSTR);
		*output = expand_env_to_value(tmp, context);
		gc_free(tmp);
		strlen++;
	}
	return (strlen);
}

static char	**join_first_arg(char **arg, char **str, t_gc_context context)
{
	char	*tmp;
	int		i;

	if (str == NULL || str[0] == NULL)
		return (str);
	i = 0;
	while (arg[i] != NULL)
		i++;
	tmp = arg[i - 1];
	arg[i - 1] = ft_strjoin(arg[i - 1], str[0], context);
	ft_array_copy(str, &str[1], context);
	gc_free(tmp);
	return (str);
}

/*  Expand a single string into environment variable values
	Exampel: "$?$USER#HalloTEST" -> 0mausperg#HalloTEST */
// ToDo: evt remouve t_strjoin for the ~ operator
char	*expand_env(char *str, t_gc_context context)
{
	int		i;
	char	*tmp;
	char	*return_value;

	return_value = NULL;
	i = 0;
	while (str[i] != '\0')
	{
		i += extract_expandable_substr(&tmp, &str[i], EXPAND_ENV);
		if (return_value == NULL)
			return_value = "";
		return_value = ft_strjoin(return_value, tmp, EXPAND_ENV);
	}
	if (str[0] == '~' && (str[1] == '\0' || str[1] == '/'))
	{
		return_value = ft_getenv("HOME", EXPAND_ENV);
		return_value = ft_strjoin(return_value, &str[1], EXPAND_ENV);
	}
	return_value = ft_strdup(return_value, context);
	return (gc_free_context(EXPAND_ENV), return_value);
}

/*	Depending on the quote status,
	expand the value (or not) and (not) split it again by white spaces,
	then convert it into the arg array. */
static char	**expand_qoute(char **arg, char *split_qoute, bool is_first,
		t_gc_context context)
{
	char		**substr;
	char		*tmp;
	static bool	is_add = false;

	substr = NULL;
	if (is_first)
		is_add = false;
	tmp = split_qoute;
	if (split_qoute[0] != '\'')
		tmp = expand_env(split_qoute, EXPAND_QUOTE);
	if (split_qoute[0] != '\'' && split_qoute[0] != '"')
		substr = split_by_whitspaces(tmp, context);
	else if (split_qoute[0] == '\'' || split_qoute[0] == '"')
	{
		substr = gc_malloc(sizeof(char *) * 2, context);
		substr[0] = ft_substr(tmp, 1, (ft_strlen(tmp) - 2), context);
		substr[1] = NULL;
	}
	if (!is_first && is_add && !ft_isspace(tmp[0]))
		substr = join_first_arg(arg, substr, context);
	if (substr != NULL && substr[0] != NULL)
		is_add = true;
	if (ft_strlen(tmp) > 0 && ft_isspace(tmp[ft_strlen(tmp) - 1]))
		is_add = false;
	return (gc_free_context(EXPAND_QUOTE), ft_array_join(arg, substr, context));
}

/*	Expand an argument array like in bash,
	and save the resulting array at the given pointer address. */
void	expand_arg(char ***arg, t_gc_context context)
{
	char	**split_qoute;
	bool	is_add;
	int		i;
	char	**new_arg;

	i = -1;
	new_arg = NULL;
	while ((*arg) != NULL && (*arg)[++i] != NULL)
	{
		split_qoute = split_by_qoute((*arg)[i], EXPAND_ARG);
		gc_free((*arg)[i]);
		is_add = true;
		while (split_qoute[0] != NULL)
		{
			new_arg = expand_qoute(new_arg, split_qoute[0], is_add, EXPAND_ARG);
			is_add = false;
			split_qoute++;
		}
	}
	gc_free(*arg);
	*arg = ft_array_join(new_arg, NULL, context);
	gc_free_context(EXPAND_ARG);
}
