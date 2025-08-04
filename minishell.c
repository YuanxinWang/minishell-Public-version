/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 14:23:13 by mausperg          #+#    #+#             */
/*   Updated: 2025/08/04 10:50:32 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_global	*global_holder(void)
{
	static t_global	global;

	return (&global);
}

static void	init_global(void)
{
	global_holder()->exit_code = 0;
	global_holder()->is_child = false;
	global_holder()->skip_redir_in = false;
	global_holder()->skip_redir_out = false;
}

int	main(int argc, char **argv, char **env)
{
	t_sh_prompt	*sh_promt;

	(void)argc;
	(void)argv;
	init_global();
	init_signal();
	init_env(env);
	update_env_shell_level();
	if (env == NULL || env[0] == NULL)
		update_pwd_env();
	while (1)
	{
		sh_promt = from_input_to_ast("minishell>");
		execute(sh_promt);
		gc_free_context(AST);
	}
	return (EXIT_SUCCESS);
}
