/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_builtin.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/18 10:23:10 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/30 17:34:37 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

bool	is_builtin(t_sh_prompt *node)
{
	if (ft_strncmp(node->arg[0], "echo", 5) == 0)
		return (true);
	if (ft_strncmp(node->arg[0], "cd", 3) == 0)
		return (true);
	if (ft_strncmp(node->arg[0], "pwd", 4) == 0)
		return (true);
	if (ft_strncmp(node->arg[0], "export", 7) == 0)
		return (true);
	if (ft_strncmp(node->arg[0], "unset", 6) == 0)
		return (true);
	if (ft_strncmp(node->arg[0], "env", 4) == 0)
		return (true);
	if (ft_strncmp(node->arg[0], "exit", 5) == 0)
		return (true);
	return (false);
}

// ToDo: remove (void)global
// ToDo: Default return Value
int	exec_builtin(t_global *global, t_sh_prompt *node)
{
	expand_arg(global, node->arg, AST);
	(void)global;
	if (ft_strncmp(node->arg[0], "echo", 5) == 0)
		return (echo_builtin(&node->arg[1]));
	if (ft_strncmp(node->arg[0], "cd", 3) == 0)
		return (cd_builtin(&node->arg[1]));
	if (ft_strncmp(node->arg[0], "pwd", 4) == 0)
		return (pwd_builtin());
	if (ft_strncmp(node->arg[0], "export", 7) == 0)
		return (export_builtin(&node->arg[1]));
	if (ft_strncmp(node->arg[0], "unset", 6) == 0)
		return (unset_builtin(&node->arg[1]));
	if (ft_strncmp(node->arg[0], "env", 4) == 0)
		return (env_builtin());
	if (ft_strncmp(node->arg[0], "exit", 5) == 0)
		return (exit_builtin(&node->arg[1]));
	return (0);
}
