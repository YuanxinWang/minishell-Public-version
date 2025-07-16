/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 14:23:13 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/16 15:49:51 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	main(int argc, char **argv, char **env)
{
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
	arg[0] = "ls";
	arg[1] = "-la";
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

	gc_free_context(EXEC);
	return (EXIT_SUCCESS);
}




/// Doule pipe:
// t_sh_prompt	sh_promt;
// t_sh_prompt	sh_promt1;
// t_sh_prompt	sh_promt2;
// t_sh_prompt	sh_promt3;
// t_sh_prompt	sh_promt4;
// t_global	global;
// char **arg;

// (void)argc;
// (void)argv;
// (void)env;
// global.env = env;

// arg = gc_malloc(sizeof(char *) * 3, EXEC);
// arg[0] = NULL;
// arg[1] = NULL;
// arg[2] = NULL;
// sh_promt.type = PIPE;
// sh_promt.arg = arg;
// sh_promt.left = &sh_promt3;
// sh_promt.right = &sh_promt4;

// arg = gc_malloc(sizeof(char *) * 3, EXEC);
// arg[0] = "/bin/ls";
// arg[1] = "-la";
// arg[2] = NULL;
// sh_promt1.type = COMMAND;
// sh_promt1.arg = arg;
// sh_promt1.left = NULL;
// sh_promt1.right = NULL;

// arg = gc_malloc(sizeof(char *) * 3, EXEC);
// arg[0] = "/usr/bin/grep";
// arg[1] = "mini";
// arg[2] = NULL;
// sh_promt2.type = COMMAND;
// sh_promt2.arg = arg;
// sh_promt2.left = NULL;
// sh_promt2.right = NULL;

// arg = gc_malloc(sizeof(char *) * 3, EXEC);
// arg[0] = NULL;
// arg[1] = NULL;
// arg[2] = NULL;
// sh_promt3.type = PIPE;
// sh_promt3.arg = arg;
// sh_promt3.left = &sh_promt1;
// sh_promt3.right = &sh_promt2;

// arg = gc_malloc(sizeof(char *) * 3, EXEC);
// arg[0] = "/usr/bin/grep";
// arg[1] = ".c";
// arg[2] = NULL;
// sh_promt4.type = COMMAND;
// sh_promt4.arg = arg;
// sh_promt4.left = NULL;
// sh_promt4.right = NULL;

