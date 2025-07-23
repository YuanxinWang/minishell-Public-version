/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_handler.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 14:30:17 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/23 11:02:13 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*ft_getenv(const char *name, t_gc_context context)
{
	t_list	*lst;
	char	**env;
	char	*envvalue;

	lst = find_env(name);
	if (lst == NULL)
		return (NULL);
	env = split_env(lst->content, GETENV);
	if (env[1] == NULL)
		return (gc_free_context(GETENV), NULL);
	envvalue = ft_strdup(env[1], context);
	return (gc_free_context(GETENV), envvalue);
}

// ToDo: set it at the alphabetical
void	ft_setenv(const char *name, const char *value, int overwrite)
{
	t_list	*lst;
	char	*new_env;

	new_env = (char *)name;
	if (value != NULL)
		new_env = ft_strjoin(ft_strjoin(name, "=", SETENV), value, INIT_ENV);
	lst = find_env(name);
	if (lst != NULL)
	{
		if (overwrite == false)
			return ;
		gc_free(lst->content);
		lst->content = new_env;
		gc_free_context(SETENV);
		return ;
	}
	ft_lstadd_back(env_holder(), ft_lstnew(new_env, INIT_ENV));
	gc_free_context(SETENV);
}

// ToDo: Check if the use of a gc_collector is realy sensfull at this point...
// maby it is better to have a normal libft and then a gc libft...
int	ft_unsetenv(const char *name)
{
	t_list	*lst;
	t_list	*lst_before;
	char	**env;

	lst = env_holder()[0];
	lst_before = NULL;
	while (lst != NULL)
	{
		env = split_env(lst->content, UNSETENV);
		if (env != NULL && env[0] != NULL && ft_strncmp(name, env[0],
				(ft_strlen(name) + 1)) == 0)
		{
			if (lst_before == NULL)
				env_holder()[0] = lst->next;
			else
				lst_before->next = lst->next;
			gc_free(lst->content);
			gc_free(lst);
			return (gc_free_context(UNSETENV), EXIT_SUCCESS);
		}
		lst_before = lst;
		lst = lst->next;
	}
	return (gc_free_context(UNSETENV), EXIT_FAILURE);
}
