/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   take_input.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yuawang <yuawang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 13:30:50 by yuawang           #+#    #+#             */
/*   Updated: 2025/07/23 13:33:45 by yuawang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

// **!!** input is created by readline, and is not added in gc. Freed mannually.
// on call: (no loop - only one valid input per call) - like get next line
// print out promt (probably minishell path in our case)
// take user input and store history
// exception: when inputing only a new line, treat as invalid input and restart
// when input is only white spaces, restore history and treat as invalid input
// readline takes care of malloc automatically. Need to be freed after using
char	*take_user_input(char *promt)
{
	char	*input;
	char	*tmp;

	input = NULL;
	while (1)
	{
		if (input)
			free(input);
		input = readline(promt);
		if (input == NULL)
			error_exit("parsing", "readline failed", 1);
		if (input[0])
		{
			add_history(input);
			tmp = input;
			while (ft_isspace(*tmp))
				tmp++;
			if (*tmp == '\0')
				continue ;
			tmp = ft_strdup(tmp, PARSING);
			return (free(input), tmp);
		}
	}
}
