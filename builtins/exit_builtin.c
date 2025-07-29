/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_builtin.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 09:20:48 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/29 11:21:27 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

/// @brief Check if the string is numeric.
/// @return True if the string is numeric, false otherwise.
static bool	is_str_numeric(char *str)
{
	if (*str == '+' || *str == '-')
		str++;
	if (!ft_isdigit(*str))
		return (false);
	while (*str != '\0' && ft_isdigit(*str))
		str++;
	if (*str != '\0')
		return (false);
	return (true);
}

/// @brief Check if the numbers as string is above the integer range.
/// @return True if the number is above the integer range, false otherwise.
static bool	is_above_int_limit(char *int_str)
{
	const char	*max_int = "2147483647";
	const char	*min_int = "-2147483648";
	size_t		count;

	count = 0;
	if (*int_str == '+')
		int_str++;
	while (int_str[count] != '\0')
		count++;
	if (count > 12)
		return (true);
	if (count == 10)
	{
		if (ft_strncmp(max_int, int_str, 11) < 0)
			return (true);
	}
	if (count == 11)
	{
		if (ft_strncmp(min_int, int_str, 12) < 0)
			return (true);
	}
	return (false);
}

// give its struct which tells how the process comand heis dier was called
// in place of exit() should still be freed ferschiedene things
int	exit_builtin(char **arg)
{
	if (arg == NULL || arg[0] == NULL)
	{
		ft_putendl_fd("exit", STDOUT_FILENO);
		clean_exit(EXIT_SUCCESS);
	}
	if (arg[1] != NULL)
		return (print_error("exit", "too many arguments", 1), 1);
	if (is_str_numeric(arg[0]) && !is_above_int_limit(arg[0]))
	{
		ft_putendl_fd("exit", STDOUT_FILENO);
		clean_exit(ft_atoi(arg[0]));
	}
	return (print_error("exit", "numeric argument required", 2), 2);
}

// int main()
// {
// 	char **arg;

// arg = gc_malloc(sizeof(char *) * 2, ENV);
// 	arg[0] = "34";
// 	arg[1] = NULL;
// 	exit_builtin(arg);
// 	gc_free_all();
// }

// int main(int *argc, char **argv, char **env)
// {
// 	char *input;
// 	while (true)
// 	{
// 		input = readline("shell >");
// 		if (ft_strncmp("exit", input, 4) == 0)
// 		{
// 			exit_builtin(NULL);
// 		}
// 	}
// }
