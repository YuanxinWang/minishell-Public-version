/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bool_helping_functions.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yuawang <yuawang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 14:39:18 by yuawang           #+#    #+#             */
/*   Updated: 2025/07/28 13:09:33 by yuawang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

bool	ft_isspace(char c)
{
	return (c == ' ' || (c >= 9 && c <= 13));
}

bool	is_special_char(char c)
{
	return (c == '>' || c == '<' || c == '|' || ft_isspace(c));
}

bool	have_leftovers(char **line, int j)
{
	if (!j)
		return (false);
	return (!is_special_char((*line)[j - 1]));
}

bool	is_rdrct(t_token_type t)
{
	return (t == REDIRECT_IN || t == REDIRECT_OUT
		|| t == APPEND || t == HERE_DOC_TOKEN);
}
