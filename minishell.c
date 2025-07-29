/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 14:23:13 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/28 14:54:26 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	main(int argc, char **argv, char **env)
{
	(void)argc;
	(void)argv;
	(void)env;
	signal_init();
	init_env(env);

	// 	t_sh_prompt	sh_promt1;
	// t_global	global;
	// char **arg;

	// global.env = env;

	// char *line = "";
	// while (strncmp(line, "ping", 5) != 0)
	// {
	// 	line = readline(">");
	// }
	

	// arg = gc_malloc(sizeof(char *) * 3, EXEC);
	// arg[0] = "./test";
	// arg[1] = "8.8.8.8";
	// arg[2] = NULL;
	// sh_promt1.type = COMMAND;
	// sh_promt1.arg = arg;
	// sh_promt1.left = NULL;
	// sh_promt1.right = NULL;

	// execute(&global, &sh_promt1);
	// // execute(&global, &sh_promt1);
	// // while (strncmp(line, "env", 5) != 0)
	// // {
	// // 	line = readline(">");
	// // }
	// // env_builtin();

	// // while (strncmp(line, "pwd", 5) != 0)
	// // {
	// // 	line = readline(">");
	// // }
	// // pwd_builtin();

	// while (strncmp(line, "exit", 5) != 0)
	// {
	// 	line = readline(">");
	// }
	// exit_builtin(NULL);

	gc_free_context(EXEC);
	return (EXIT_SUCCESS);
}
