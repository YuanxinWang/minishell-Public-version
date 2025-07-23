/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 14:23:13 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/23 10:59:12 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	main(int argc, char **argv, char **env)
{
	(void)argc;
	(void)argv;
	(void)env;

	init_env(env);

	printf("%s\n", ft_getenv("USER", ENV));
	ft_setenv("USER", "", true);
	printf("%s\n", ft_getenv("USER", ENV));
	ft_unsetenv("USER");
	printf("%s\n", ft_getenv("USER", ENV));
	gc_free_context(INIT_ENV);

	gc_free_context(ENV);
  	return (EXIT_SUCCESS);
}
