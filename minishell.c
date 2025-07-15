/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 14:23:13 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/15 20:43:07 by mausperg         ###   ########.fr       */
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
	arg[0] = NULL;
	arg[1] = NULL;
	arg[2] = NULL;
	sh_promt.type = PIPE;
	sh_promt.arg = arg;
	sh_promt.fd_in = STDIN_FILENO;
	sh_promt.fd_out = STDOUT_FILENO;
	sh_promt.left = &sh_promt1;
	sh_promt.right = &sh_promt2;

	arg = gc_malloc(sizeof(char *) * 3, EXEC);
	arg[0] = "/bin/ls";
	arg[1] = "-la";
	arg[2] = NULL;
	sh_promt1.type = COMMAND;
	sh_promt1.arg = arg;
	sh_promt1.fd_in = STDIN_FILENO;
	sh_promt1.fd_out = STDOUT_FILENO;
	sh_promt1.left = NULL;
	sh_promt1.right = NULL;

	arg = gc_malloc(sizeof(char *) * 3, EXEC);
	arg[0] = "/bin/grep";
	arg[1] = "mini";
	arg[2] = NULL;
	sh_promt2.type = COMMAND;
	sh_promt2.arg = arg;
	sh_promt2.fd_in = STDIN_FILENO;
	sh_promt2.fd_out = STDOUT_FILENO;
	sh_promt2.left = NULL;
	sh_promt2.right = NULL;

	execute(&global, &sh_promt);

	gc_free_context(EXEC);
	return (EXIT_SUCCESS);
}
