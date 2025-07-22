/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_handler.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 14:30:17 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/22 15:14:02 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

// static t_list	*g_env;

// // ToDo: free wenn ft_lstnew faild free ft_spilt() env.
// void	init_env(char **env)
// {
// 	t_list	*new_list;

// 	env = ft_split(*env, '\n', INIT_ENV);
// 	while (*env != NULL)
// 	{
// 		new_list = ft_lstnew(*env, INIT_ENV);
// 		ft_lstadd_back(&g_env, new_list);
// 		env++;
// 	}
// }

// // has to bee gc_free_context() GETENV 
// char	*ft_getenv(const char *name)
// {
// 	t_list	*lst;
// 	char	**env;

// 	lst = g_env;
// 	while (lst != NULL)
// 	{
// 		env = ft_split(lst->content, '=', GETENV);
// 		if (env != NULL && env[0] != NULL && ft_strncmp(name, env[0],
// 				(ft_strlen(name) + 1)) == 0)
// 		{
// 			return (env[1]);
// 		}
// 		lst = lst->next;
// 	}
// 	return (NULL);
// }

// int	ft_setenv(const char *name, const char *value, int overwrite)
// {

// }

// int	ft_unsetenv(const char *name)
// {

// }

// void	print_all_env(void)
// {

// }