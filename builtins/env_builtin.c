/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_builtin.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/25 09:46:54 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/25 09:58:54 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	env_builtin(void)
{
	char **env;

	env = ft_getenv_array(true, ENV_BUILTIN);
	while (env != NULL && *env != NULL)
	{
		ft_putendl_fd(*env, STDOUT_FILENO);
		env++;
	}
	return (EXIT_SUCCESS);
}
