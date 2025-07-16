/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   take_input.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yuawang <yuawang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 13:30:50 by yuawang           #+#    #+#             */
/*   Updated: 2025/07/15 12:13:19 by yuawang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <readline/readline.h>
// readline, rl_on_new_line, rl_replace_line, rl_redisplay
#include <readline/history.h>
// add_history, rl_clear_history
#include <stdio.h>
#include <stdlib.h>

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
			return (NULL);
		if (input[0])
		{
			add_history(input);
			tmp = input;
			while (ft_isspace(*tmp))
				tmp++;
			if (*tmp == '\0')
				continue ;
			tmp = ft_strdup(tmp);
			if (!tmp)
				return (free(input), NULL);
			return (free(input), tmp);
		}
	}
}

// bash test:
// echo hello -> hello
// echo "hello" -> hello
// echo"hello" -> echohello: command not found
char	**split_input(char *input)
{
	char	**arg_arr;

	
}

int	main(void)
{
	char	*input;

	input = take_user_input("Plese input: ");
	printf("%s\n", input);
	return (0);
}
