/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset_builtin.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/25 11:02:11 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/25 11:06:46 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	unset_builtin(char **arg)
{
	while (arg != NULL && *arg  != NULL)
	{
		ft_unsetenv(*arg);
		arg++;
	}
	return (EXIT_SUCCESS);
}
