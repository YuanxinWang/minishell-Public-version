/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal_handler.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/25 11:55:35 by mausperg          #+#    #+#             */
/*   Updated: 2025/08/08 17:38:46 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

// displays a new prompt and a new line
static void	sigint_handler(int signum)
{
	(void)signum;
	rl_replace_line("", 0);
	rl_on_new_line();
	write(STDOUT_FILENO, "\n", 1);
	rl_redisplay();
	global_holder()->exit_code = EXIT_FAILURE;
}

static void	sigquit_handler(int signum)
{
	(void)signum;
	g_is_signal_received = 1;
}

void	init_signal(void)
{
	struct sigaction	sa_sigint;
	struct sigaction	sa_sigquit;

	ft_memset(&sa_sigint, 0, sizeof(sa_sigint));
	ft_memset(&sa_sigquit, 0, sizeof(sa_sigquit));
	sa_sigint.sa_handler = sigint_handler;
	sigemptyset(&sa_sigint.sa_mask);
	if (sigaction(SIGINT, &sa_sigint, NULL) == -1)
		error_exit("sigaction", strerror(errno), 2);
	sa_sigquit.sa_handler = SIG_IGN;
	sigemptyset(&sa_sigquit.sa_mask);
	if (sigaction(SIGQUIT, &sa_sigquit, NULL) == -1)
		error_exit("sigaction", strerror(errno), 2);
}

void	signal_ignore(void)
{
	struct sigaction	sa_sigint;
	struct sigaction	sa_sigquit;

	ft_memset(&sa_sigint, 0, sizeof(sa_sigint));
	ft_memset(&sa_sigquit, 0, sizeof(sa_sigquit));
	sa_sigint.sa_handler = SIG_IGN;
	sigemptyset(&sa_sigint.sa_mask);
	if (sigaction(SIGINT, &sa_sigint, NULL) == -1)
		error_exit("sigaction", strerror(errno), 2);
	sa_sigquit.sa_handler = sigquit_handler;
	sigemptyset(&sa_sigquit.sa_mask);
	if (sigaction(SIGQUIT, &sa_sigquit, NULL) == -1)
		error_exit("sigaction", strerror(errno), 2);
}

void	signal_default(void)
{
	struct sigaction	sa;

	ft_memset(&sa, 0, sizeof(sa));
	sa.sa_handler = SIG_DFL;
	sigemptyset(&sa.sa_mask);
	if (sigaction(SIGINT, &sa, NULL) == -1)
		error_exit("sigaction", strerror(errno), 2);
	if (sigaction(SIGQUIT, &sa, NULL) == -1)
		error_exit("sigaction", strerror(errno), 2);
}
