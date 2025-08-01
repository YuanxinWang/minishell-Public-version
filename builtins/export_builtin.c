/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_builtin.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 13:23:01 by mausperg          #+#    #+#             */
/*   Updated: 2025/08/01 18:46:51 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	print_env(void)
{
	t_list	*lst;
	char	**env;

	lst = env_holder()[0];
	while (lst != NULL)
	{
		env = split_env(lst->content, EXPORT_BUILTIN);
		ft_putstr_fd("declare -x ", STDOUT_FILENO);
		ft_putstr_fd(env[0], STDOUT_FILENO);
		if (env[1] != NULL)
		{
			ft_putstr_fd("=\"", STDOUT_FILENO);
			ft_putstr_fd(env[1], STDOUT_FILENO);
			ft_putstr_fd("\"", STDOUT_FILENO);
		}
		ft_putstr_fd("\n", STDOUT_FILENO);
		gc_free_context(EXPORT_BUILTIN);
		lst = lst->next;
	}
	return (EXIT_SUCCESS);
}

static bool	is_valid_name(char *name)
{
	int	i;

	if (name[0] == '\0' || name[0] == '=' || ft_isdigit(name[0]) == true)
		return (false);
	i = 0;
	while (name[i] != '\0' && name[i] != '=' &&
			(ft_isalnum(name[i]) || name[i] == '_'))
		i++;
	if (name[i] != '\0' && name[i] != '=')
		return (false);
	return (true);
}

static void	print_export_error(char *arg)
{
	char	*error_msg;

	error_msg = ft_strjoin("`", arg, EXPORT_BUILTIN);
	error_msg = ft_strjoin(error_msg, "\': not a valid identifier",
			EXPORT_BUILTIN);
	print_error("export", error_msg, 1);
	gc_free_context(EXPORT_BUILTIN);
}

int	export_builtin(char **arg)
{
	char	**env;
	int		return_code;

	return_code = EXIT_SUCCESS;
	if (*arg == NULL)
		return (print_env());
	while (*arg != NULL)
	{
		if (is_valid_name(*arg) == false)
		{
			print_export_error(*arg);
			return_code = EXIT_FAILURE;
			arg++;
			continue ;
		}
		env = split_env(*arg, EXPORT_BUILTIN);
		if (env[1] == NULL)
			ft_setenv(env[0], env[1], false);
		else
			ft_setenv(env[0], env[1], true);
		gc_free_context(EXPORT_BUILTIN);
		arg++;
	}
	return (return_code);
}
