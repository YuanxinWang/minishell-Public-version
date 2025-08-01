/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 14:23:13 by mausperg          #+#    #+#             */
/*   Updated: 2025/08/01 19:07:28 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	main(int argc, char **argv, char **env)
{
	t_global	global;
	t_sh_prompt	*sh_promt;

	(void)argc;
	(void)argv;
	global.exit_code = 0;
	global.is_child = false;
	global.skip_redir_in = false;
	global.skip_redir_out = false;
	signal_init();
	init_env(env);
	update_env_shell_level();
	if (env == NULL || env[0] == NULL)
		update_pwd_env();
	while (1)
	{
		sh_promt = from_input_to_ast("minishell>");
		execute(&global, sh_promt);
		gc_free_context(AST);
	}
	return (EXIT_SUCCESS);
}
