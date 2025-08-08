/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_builtin.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yuawang <yuawang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 09:20:48 by mausperg          #+#    #+#             */
/*   Updated: 2025/08/08 14:17:36 by yuawang          ###   ########.fr       */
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
static bool	is_above_int_limit(char *long_str)
{
	const char	*max_long = "9223372036854775807";
	const char	*min_long = "-9223372036854775808";
	size_t		count;

	count = 0;
	if (*long_str == '+')
		long_str++;
	while (long_str[count] != '\0')
		count++;
	if (count > 21)
		return (true);
	if (count == 19)
	{
		if (ft_strncmp(max_long, long_str, 20) < 0)
			return (true);
	}
	if (count == 20)
	{
		if (ft_strncmp(min_long, long_str, 21) < 0)
			return (true);
	}
	return (false);
}

int	exit_builtin(char **arg)
{
	if (arg == NULL || arg[0] == NULL)
	{
		// ft_putendl_fd("exit", STDOUT_FILENO);
		clean_exit(global_holder()->exit_code);
	}
	if (is_str_numeric(arg[0]) && !is_above_int_limit(arg[0]))
	{
		if (arg[1] != NULL)
			return (print_error("exit", "too many arguments"), 1);
		// ft_putendl_fd("exit", STDOUT_FILENO);
		clean_exit(ft_atoi(arg[0]));
	}
	print_error(ft_strjoin("exit: ", arg[0], EXIT_BUILTIN),
		"numeric argument required");
	clean_exit(255);
	return (255);
}
