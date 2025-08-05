/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 10:26:58 by mausperg          #+#    #+#             */
/*   Updated: 2025/08/04 16:13:42 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_list	**env_holder(void)
{
	static t_list	*env = NULL;

	return (&env);
}

void	init_env(char **env)
{
	t_list	*new_list;

	while (*env != NULL)
	{
		new_list = ft_lstnew(ft_strdup(*env, INIT_ENV), INIT_ENV);
		ft_lstadd_back(env_holder(), new_list);
		env++;
	}
}

char	**split_env(char *env, t_gc_context context)
{
	char	**env_split;
	int		i;

	env_split = gc_malloc(sizeof(char *) * 3, context);
	env_split[2] = NULL;
	i = 0;
	while (env[i] != '=' && env[i] != '\0')
		i++;
	if (env[i] == '=')
		env_split[1] = ft_strdup(&env[i + 1], context);
	if (env[i] == '\0')
		env_split[1] = NULL;
	env_split[0] = gc_malloc(sizeof(char) * (i + 1), context);
	env_split[0][i] = '\0';
	while (--i > -1)
		env_split[0][i] = env[i];
	return (env_split);
}

t_list	*find_env(const char *name)
{
	t_list	*lst;
	char	**env;

	lst = env_holder()[0];
	while (lst != NULL)
	{
		env = split_env(lst->content, FIND_ENV);
		if (env != NULL && env[0] != NULL && ft_strncmp(name, env[0],
				(ft_strlen(name) + 1)) == 0)
		{
			return (gc_free_context(FIND_ENV), lst);
		}
		gc_free_context(FIND_ENV);
		lst = lst->next;
	}
	return (NULL);
}

void	update_pwd_env(void)
{
	char	*cwd;

	cwd = getcwd(NULL, 0);
	if (cwd == NULL)
	{
		error_exit("malloc", strerror(errno), 1);
	}
	ft_setenv("OLDPWD", ft_getenv("PWD", UPDATE_PWD_ENV), true);
	ft_setenv("PWD", cwd, true);
	gc_free_context(UPDATE_PWD_ENV);
	free(cwd);
}
