/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_handler.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/30 10:25:30 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/31 19:03:15 by mausperg         ###   ########.fr       */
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

void expand_env(t_global *global, char **str, t_gc_context context)
{
	int i;
	char *tmp;
	char *value;
	char *return_value;

	return_value = NULL;
	i = 0;
	while (str[0][i] != '\0')
	{
		i += extract_expandable_substr(global, &value, &str[0][i], context);
		tmp = return_value;
		if (return_value == NULL)
			return_value = "";
		return_value = ft_strjoin(return_value, value, EXPAND_ENV);
		gc_free(value);
		gc_free(tmp);
	}
	str[0] = ft_strdup(return_value, context);
	gc_free_context(EXPAND_ENV);
}

bool expand_quote(t_global *global, char **str, t_gc_context context)
{
	char **split;
	char *substr;
	char *result;
	char *tmp;
	bool expand;

	result = NULL;
	split = split_by_qoute(str[0], &expand, EXPAND_QUOTE);
	while (*split != NULL)
	{
		substr = split[0];
		if (*split[0] == '\'' || *split[0] == '"')
			substr = ft_substr(split[0], 1, (ft_strlen(split[0]) - 2), EXPAND_QUOTE);
		if (*split[0] != '\'')
			expand_env(global, &substr, EXPAND_QUOTE);
		tmp = result;
		if (result == NULL)
			result = "";
		result = ft_strjoin(result, substr, EXPAND_QUOTE);
		gc_free(substr);
		gc_free(tmp);
		split++;
	}
	str[0] = ft_strdup(result, context);
	return (gc_free_context(EXPAND_QUOTE), expand);
}

void expand_arg(t_global *global, char **arg, t_gc_context context)
{
	char *tmp;
	int i;

	i = 0;
	while (arg != NULL && arg[i] != NULL)
	{
		tmp = arg[i];
		expand_quote(global, &arg[i], context);
		gc_free(tmp);
		i++;
	}
}
