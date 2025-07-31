/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_env_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 17:51:28 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/31 18:09:17 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char *expand_env_to_value(t_global *global, char *env_name, t_gc_context context)
{
	char *env_value;

	if (env_name[0] == '?')
		env_value = ft_itoa(global->exit_code, context);
	else
		env_value = ft_getenv(env_name, context);
	return (env_value);
}

bool is_env(char *str)
{
	if (str[0] == '$' && (ft_isalnum(str[1]) || str[1] == '?'))
		return (true);
	return (false);
}
