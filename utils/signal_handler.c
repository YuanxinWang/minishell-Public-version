/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal_handler.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/25 11:55:35 by mausperg          #+#    #+#             */
/*   Updated: 2025/08/08 10:28:59 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

// ToDo: readline lib remuve new line from history...
// displays a new prompt on a new line
static void	sigint_handler(int signum)
{
	(void)signum;
	rl_replace_line("", 0);
	rl_on_new_line();
	write(STDOUT_FILENO, "\n", 1);
	rl_redisplay();
}

// ToDo: set correct error handeling,
//	check if it is even needet to handel erros hir?
// ToDo: maby it is better to yust use on signal hander for both signals.
void	init_signal(void)
{
	struct sigaction	sa_sigint;
	struct sigaction	sa_sigquit;

	ft_memset(&sa_sigint, 0, sizeof(sa_sigint));
	ft_memset(&sa_sigquit, 0, sizeof(sa_sigquit));
	sa_sigint.sa_handler = sigint_handler;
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

void	signal_ignore(void)
{
	struct sigaction	sa;

	ft_memset(&sa, 0, sizeof(sa));
	sa.sa_handler = SIG_IGN;
	sigemptyset(&sa.sa_mask);
	if (sigaction(SIGINT, &sa, NULL) == -1)
	{
		perror("sigaction");
		exit(EXIT_FAILURE);
	}
	if (sigaction(SIGQUIT, &sa, NULL) == -1)
	{
		perror("sigaction");
		exit(EXIT_FAILURE);
	}
}

void	signal_default(void)
{
	struct sigaction	sa;

	ft_memset(&sa, 0, sizeof(sa));
	sa.sa_handler = SIG_DFL;
	sigemptyset(&sa.sa_mask);
	if (sigaction(SIGINT, &sa, NULL) == -1)
	{
		perror("sigaction");
		exit(EXIT_FAILURE);
	}
	if (sigaction(SIGQUIT, &sa, NULL) == -1)
	{
		perror("sigaction");
		exit(EXIT_FAILURE);
	}
}
