/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_handler.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/30 10:25:30 by mausperg          #+#    #+#             */
/*   Updated: 2025/08/01 18:43:20 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int extract_expandable_substr(t_global *global, char **output,
			char *input, t_gc_context context)
{
	int strlen;
	char *tmp;

	strlen = 0;
	if (!(is_env(input)))
	{
		while (!is_env(&input[strlen]) && input[strlen] != '\0')
			strlen++;
		*output = ft_substr(input, 0, strlen, context);
	}
	else if (is_env(input))
	{
		while (ft_isalnum(input[1 + strlen]))
			strlen++;
		if (strlen == 0)
			strlen = 1;
		tmp = ft_substr(input, 1, strlen, EXTRACT_EXPANDABLE_SUBSTR);
		*output = expand_env_to_value(global, tmp, context);
		gc_free(tmp);
		strlen++;
	}
	return (strlen);
}

static char **join_first_arg(char **arg, char **str, t_gc_context context)
{
	char *tmp;
	int i;

	if (str == NULL || str[0] == NULL)
		return (arg);
	if (arg == NULL || arg[0] == NULL)
	{
		arg = gc_malloc(sizeof(char *) * 2, context);
		arg[0] = str[0];
		arg[1] = NULL;
		ft_array_copy((void *)str, (void *)str[1], context);
		return (arg);
	}
	i = 0;
	while (arg[i] != NULL)
		i++;
	tmp = arg[i - 1];
	arg[i -1] = ft_strjoin(arg[i - 1], str[0], context);
	ft_array_copy((void **)str, (void **)&(str[1]), context);
	gc_free(tmp);
	return (str);
}

static char	**expand_qoute(t_global *global, char **arg, char **split_qoute, bool add, t_gc_context context)
{
	char **substr;
	char *tmp;

	tmp = split_qoute[0];
	if (split_qoute[0][0] != '\'')
		tmp = expand_env(global, split_qoute, EXPAND_QUOTE);
	if (split_qoute[0][0] != '\'' && split_qoute[0][0] != '"')
	{
		substr = split_by_whitspaces(tmp, context);
	}
	else if (split_qoute[0][0] == '\'' || split_qoute[0][0] == '"')
	{
		substr = gc_malloc(sizeof(char *) * 2, context);
		substr[0] = ft_substr(tmp, 1, (ft_strlen(tmp) - 2), context);
		substr[1] = NULL;
	}
	if (add)
	{
		substr = join_first_arg(arg, substr, context);
	}
	gc_free_context(EXPAND_QUOTE);
	return (substr);
}

char	*expand_env(t_global *global, char **str, t_gc_context context)
{
	int i;
	char *value;
	char *return_value;

	return_value = NULL;
	i = 0;
	while (str[0][i] != '\0')
	{
		i += extract_expandable_substr(global, &value, &str[0][i], EXPAND_ENV);
		if (return_value == NULL)
			return_value = "";
		return_value = ft_strjoin(return_value, value, EXPAND_ENV);
	}
	return_value = ft_strdup(return_value, context);
	return (gc_free_context(EXPAND_ENV), return_value);
}

void	expand_arg(t_global *global, char ***arg, bool *is_quoted, t_gc_context context)
{
	char **tmp;
	char **substr;
	char **split_qoute;
	int i;
	int j;
	char **new_arg;

	i = -1;
	new_arg = NULL;
	while ((*arg) != NULL && (*arg)[++i] != NULL)
	{
		split_qoute = split_by_qoute((*arg)[i], is_quoted, EXPAND_ARG);
		gc_free((*arg)[i]);
		j = -1;
		while (split_qoute[++j] != NULL)
		{
			substr = expand_qoute(global, new_arg, &split_qoute[j], (j > 0), EXPAND_ARG);
			tmp = new_arg;
			new_arg = (char **)ft_array_join((void **)new_arg, (void **)substr, context);
			gc_free(tmp);
		}
	}
	gc_free(*arg);
	*arg = new_arg;
	gc_free_context(EXPAND_ARG);
}
