/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 14:23:13 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/22 17:22:21 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// ToDo: Ask peopel, edgecases.
// ToDo: Add gc collector to all lib ft files.

// https://github.com/ilies1511
// https://www.gnu.org/savannah-checkouts/gnu/bash/manual/bash.html#What-is-a-shell_003f
// https://github.com/zstenger93/42_minishell_tester
int	main(int argc, char **argv, char **env)
{
	(void)argc;
	(void)argv;
	(void)env;

	init_env(env);
	printf("%s\n", ft_getenv("USER", ENV));
	ft_setenv("USER", "meine env !", true);
	printf("%s\n", ft_getenv("USER", ENV));

	ft_unsetenv("USER");
	printf("%s\n", ft_getenv("USER", ENV));

	gc_free_context(INIT_ENV);
	gc_free_context(ENV);
  	return (EXIT_SUCCESS);
}
