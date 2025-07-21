/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 14:23:13 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/21 10:42:09 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	main(int argc, char **argv, char **env)
{
	(void)argc;
	(void)argv;
	(void)env;

	t_sh_prompt	sh_promt;
	t_sh_prompt	sh_promt1;
	t_sh_prompt	sh_promt2;
	t_global	global;
	char **arg;

	(void)argc;
	(void)argv;
	(void)env;
	global.env = env;

	arg = gc_malloc(sizeof(char *) * 3, EXEC);
	arg[0] = "new.txt";
	arg[1] = NULL;
	arg[2] = NULL;
	sh_promt.type = APPEND_REDIR;
	sh_promt.arg = arg;
	sh_promt.left = &sh_promt1;
	sh_promt.right = NULL;

	arg = gc_malloc(sizeof(char *) * 3, EXEC);
	arg[0] = "cd";
	arg[1] = "..";
	arg[2] = NULL;
	sh_promt1.type = COMMAND;
	sh_promt1.arg = arg;
	sh_promt1.left = &sh_promt2;
	sh_promt1.right = NULL;

	arg = gc_malloc(sizeof(char *) * 3, EXEC);
	arg[0] = "/usr/bin/grep";
	arg[1] = "gc_free";
	arg[2] = NULL;
	sh_promt2.type = COMMAND;
	sh_promt2.arg = arg;
	sh_promt2.left = NULL;
	sh_promt2.right = NULL;

	execute(&global, &sh_promt);
	pwd_builtin();

	gc_free_context(EXEC);

	return (EXIT_SUCCESS);
}
