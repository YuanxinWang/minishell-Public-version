/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_handler.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 14:30:17 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/22 17:32:41 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static t_list	*g_env;

// ToDo: free wenn ft_lstnew faild free ft_spilt() env.
void	init_env(char **env)
{
	t_list	*new_list;

	while (*env != NULL)
	{
		new_list = ft_lstnew(ft_strdup(*env, INIT_ENV), INIT_ENV);
		ft_lstadd_back(&g_env, new_list);
		env++;
	}
}

void	free_env()
{
	gc_free_context(INIT_ENV);
}

// ft_getenv is returns a char * in the ENV context.
char	*ft_getenv(const char *name, t_gc_context context)
{
	t_list	*lst;
	char	**env;
	char	*return_env;

	lst = g_env;
	while (lst != NULL)
	{
		env = ft_split(lst->content, '=', GETENV);
		if (env != NULL && env[0] != NULL && ft_strncmp(name, env[0],
				(ft_strlen(name) + 1)) == 0)
		{
			return_env = ft_strdup(env[1], context);
			return (gc_free_context(GETENV), return_env);
		}
		lst = lst->next;
	}
	return (gc_free_context(GETENV), NULL);
}

void	ft_setenv(const char *name, const char *value, int overwrite)
{
	t_list	*lst;
	char	**env;
	char	*new_env;

	new_env = ft_strjoin(ft_strjoin(name, "=", SETENV), value, INIT_ENV);
	lst = g_env;
	while (lst != NULL)
	{
		env = ft_split(lst->content, '=', SETENV);
		if (env != NULL && env[0] != NULL && ft_strncmp(name, env[0],
				(ft_strlen(name) + 1)) == 0)
		{
			if (overwrite == false)
				return ;
			gc_free(lst->content);
			lst->content = new_env;
			gc_free_context(SETENV);
			return ;
		}
		lst = lst->next;
	}
	ft_lstadd_back(&g_env, ft_lstnew(new_env, INIT_ENV));
	gc_free_context(SETENV);
}

// ToDo: Check if the use of a gc_collector is realy sensfull at this point...
// maby it is better to have a normal libft and then a gc libft...
int	ft_unsetenv(const char *name)
{
	t_list	*lst;
	t_list	*lst_before;
	char	**env;


	lst = g_env;
	lst_before = NULL;
	while (lst != NULL)
	{
		env = ft_split(lst->content, '=', SETENV);
		if (env != NULL && env[0] != NULL && ft_strncmp(name, env[0],
				(ft_strlen(name) + 1)) == 0)
		{
			if (lst_before == NULL)
				g_env = lst->next;
			else
				lst_before->next = lst->next;
			gc_free(lst->content);
			gc_free(lst);
			return (EXIT_SUCCESS);
		}
		lst_before = lst;
		lst = lst->next;
	}
	return (EXIT_FAILURE);
}
