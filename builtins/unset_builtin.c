/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset_builtin.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/25 11:02:11 by mausperg          #+#    #+#             */
/*   Updated: 2025/08/08 13:46:45 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static bool	is_valid_name(char *name)
{
	int	i;

	if (name[0] == '\0' || ft_isdigit(name[0]) == true)
		return (false);
	i = 0;
	while (name[i] != '\0' && (ft_isalnum(name[i]) || name[i] == '_'))
		i++;
	if (name[i] != '\0')
		return (false);
	return (true);
}

static void	print_unset_error(char *arg)
{
	char	*error_msg;

	error_msg = ft_strjoin("`", arg, EXEC);
	error_msg = ft_strjoin(error_msg, "\': not a valid identifier", EXEC);
	print_error("unset", error_msg);
}

int	unset_builtin(char **arg)
{
	int	exit_code;

	exit_code = 0;
	while (arg != NULL && *arg != NULL)
	{
		if (is_valid_name(*arg))
			ft_unsetenv(*arg);
		else
		{
			print_unset_error(*arg);
			exit_code = 1;
		}
		arg++;
	}
	return (exit_code);
}
