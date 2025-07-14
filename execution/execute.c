/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 17:59:38 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/14 19:40:42 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

// The wait/wait pid has to be improved to forward the return value.
int execute_cmd(t_global *global, t_sh_prompt *sh_promt)
{
	pid_t	pid;

	pid = fork();
    if (pid < 0) 
	{
		print_error(sh_promt->arg[0], strerror(errno), 1);
        return (EXIT_FAILURE);
    } 
	else if (pid == 0) 
	{
        if (execve(sh_promt->arg[0], sh_promt->arg, global->env) == -1)
		{
        	print_error(sh_promt->arg[0], strerror(errno), 1);
            exit(EXIT_FAILURE);
        }
    } 
	else 
	{
        if (wait(NULL) == -1)
			return (EXIT_FAILURE);
    }
	return (EXIT_SUCCESS);
}

// A general structure, for example the env,
// also has to pass through the execution.
int	execute(t_global *global, t_sh_prompt *sh_promt)
{
	printf("%s\n", getenv("PATH"));
	execute_cmd(global, sh_promt);
	printf("Hallo\n");
	return (EXIT_SUCCESS);
}

// int	main(int argc, char **argv, char **env)
// {
// 	t_sh_prompt	sh_promt;
// 	t_global	global;
// 	char **arg;

// 	(void)argc;
// 	(void)argv;
// 	(void)env;
// 	global.env = env;
// 	arg = gc_malloc(sizeof(char *) * 3, EXEC);
// 	arg[0] = "/bin/ls";
// 	arg[1] = "-la";
// 	arg[2] = NULL;
// 	sh_promt.type = COMMAND;
// 	sh_promt.arg = arg;
// 	sh_promt.left = NULL;
// 	sh_promt.right = NULL;
// 	execute(&global, &sh_promt);
// 	gc_free_context(EXEC);
// 	return (EXIT_SUCCESS);
// }
