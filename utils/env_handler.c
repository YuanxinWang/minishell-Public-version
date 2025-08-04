/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_handler.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 14:30:17 by mausperg          #+#    #+#             */
/*   Updated: 2025/08/04 10:20:37 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

// evt. strdup for full copy of the env
// ToDo: evt. neu schreiben mit link list und ohen 2D array
char	**ft_getenv_array(bool skip_emty_env, t_gc_context context)
{
	t_list	*lst;
	char	**env;
	int		count;

	lst = env_holder()[0];
	count = 0;
	while (lst != NULL)
	{
		if (!skip_emty_env || split_env(lst->content, GETENV_ARRAY)[1] != NULL)
			count++;
		gc_free_context(GETENV_ARRAY);
		lst = lst->next;
	}
	env = gc_malloc((sizeof(char *) * (count + 1)), context);
	lst = env_holder()[0];
	count = 0;
	while (lst != NULL)
	{
		if (!skip_emty_env || split_env(lst->content, GETENV_ARRAY)[1] != NULL)
			env[count++] = lst->content;
		gc_free_context(GETENV_ARRAY);
		lst = lst->next;
	}
	env[count] = NULL;
	return (env);
}

/// @brief  The ft_getenv() function searches the environment list to find
///	the environment variable name
/// @return a pointer to the corresponding value string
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
/*
The	ft_setenv(void)  function adds the variable name to the environment
with the value value, name does not already exist.
If name does exist in the environment, then its value is changed to
value if overwrite is 1; if overwrite is 0,
then the value of name is not changed.
*/
void	ft_setenv(const char *name, const char *value, int overwrite)
{
	t_list	*lst;
	char	*new_env;

	if (value != NULL)
		new_env = ft_strjoin(ft_strjoin(name, "=", SETENV), value, INIT_ENV);
	else
		new_env = ft_strdup(name, INIT_ENV);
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

/*
 The  ft_unsetenv() function deletes the variable name from the environment.
 If name does not exist in the environment, then the function succeeds, /
	and the environment is unchanged.
*/
/// @return zero on success, or -1 on error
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

void	update_env_shell_level(void)
{
	char	*shlvl_str;
	int		shell_level;
	int		i;

	shlvl_str = ft_getenv("SHLVL", UPDATE_ENV_SHLVL);
	i = 0;
	while (shlvl_str != NULL && shlvl_str[i] != '\0'
		&& ft_isdigit(shlvl_str[i]))
		i++;
	if (shlvl_str == NULL || shlvl_str[i] != '\0' || i == 0)
	{
		ft_setenv("SHLVL", "1", true);
		return (gc_free_context(UPDATE_ENV_SHLVL));
	}
	shell_level = ft_atoi(shlvl_str);
	if (shell_level >= 1000)
	{
		ft_setenv("SHLVL", "1", true);
		return (gc_free_context(UPDATE_ENV_SHLVL));
	}
	shell_level++;
	shlvl_str = ft_itoa(shell_level, UPDATE_ENV_SHLVL);
	ft_setenv("SHLVL", shlvl_str, true);
	gc_free_context(UPDATE_ENV_SHLVL);
}
