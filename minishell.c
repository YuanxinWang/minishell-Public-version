/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 14:23:13 by mausperg          #+#    #+#             */
/*   Updated: 2025/08/11 17:36:21 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

volatile sig_atomic_t	g_is_signal_received;

t_global	*global_holder(void)
{
	static t_global	global;

	return (&global);
}

static void	init_global(void)
{
	global_holder()->exit_code = 0;
	global_holder()->is_child = false;
}

int	main(int argc, char **argv, char **env)
{
	t_sh_prompt	*sh_promt;

	(void)argc;
	(void)argv;
	init_global();
	init_signal();
	init_env(env);
	rl_catch_signals = 0;
	update_env_shell_level();
	if (env == NULL || env[0] == NULL)
		update_pwd_env();
	while (1)
	{
		sh_promt = from_input_to_ast("minishell>");
		if (sh_promt != NULL)
			execute(sh_promt);
		gc_free_context(AST);
	}
	return (EXIT_SUCCESS);
}
