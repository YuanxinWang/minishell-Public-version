/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 14:23:13 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/14 19:34:54 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// char *test = gc_malloc(50, ENV);
// test[0] = 'H';
// gc_free_one(test, ENV);

	// char **arg;

	// arg = gc_malloc(sizeof(char *) * 4, ENV);
	// arg[0] = "../minishell/builtins/../../";
	// arg[1] = NULL;
	// arg[2] = " test xxxx alksdfj ";
	// arg[3] = NULL;
	// echo_builtin(arg);
	// cd_builtin(arg);
	// gc_free_all();
	// pwd_builtin();

int	main(int argc, char **argv, char **env)
{
	t_sh_prompt	sh_promt;
	t_global	global;
	char **arg;

	(void)argc;
	(void)argv;
	(void)env;
	global.env = env;

	arg = gc_malloc(sizeof(char *) * 3, EXEC);
	arg[0] = "/bin/ls";
	arg[1] = "-la";
	arg[2] = NULL;
	sh_promt.type = COMMAND;
	sh_promt.arg = arg;
	sh_promt.left = NULL;
	sh_promt.right = NULL;

	execute(&global, &sh_promt);

	gc_free_context(EXEC);
	return (EXIT_SUCCESS);
}
