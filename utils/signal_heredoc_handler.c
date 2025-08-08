/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal_heredoc_handler.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 11:50:47 by mausperg          #+#    #+#             */
/*   Updated: 2025/08/08 11:51:13 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

// ToDo: readline lib remuve new line from history...
// displays a new prompt on a new line
static void	heredoc_sigint_handler(int signum)
{
	(void)signum;
	g_is_heredoc_end = 1;
	write(STDOUT_FILENO, "\n", 2);
	close(STDIN_FILENO);
}

// ToDo: set correct error handeling,
//	check if it is even needet to handel erros hir?
// ToDo: maby it is better to yust use on signal hander for both signals.
void	heredoc_signal(void)
{
	struct sigaction	sa_sigint;
	struct sigaction	sa_sigquit;

	ft_memset(&sa_sigint, 0, sizeof(sa_sigint));
	ft_memset(&sa_sigquit, 0, sizeof(sa_sigquit));
	sa_sigint.sa_handler = heredoc_sigint_handler;
	sigemptyset(&sa_sigint.sa_mask);
	if (sigaction(SIGINT, &sa_sigint, NULL) == -1)
	{
		perror("sigaction");
		exit(EXIT_FAILURE);
	}
	sa_sigquit.sa_handler = SIG_IGN;
	sigemptyset(&sa_sigquit.sa_mask);
	if (sigaction(SIGQUIT, &sa_sigquit, NULL) == -1)
	{
		perror("sigaction");
		exit(EXIT_FAILURE);
	}
}
