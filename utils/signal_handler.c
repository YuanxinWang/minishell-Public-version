/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal_handler.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/25 11:55:35 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/25 16:08:22 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

// displays a new prompt on a new line
static void sigint_handler(int signum) {
    (void)signum;
    write(STDOUT_FILENO, "\n", 1);
    // ToDo: readline lib remuve new line from history...
}

// ToDo: set correct error handeling, check if it is even needet to handel erros hir?
// ToDo: maby it is better to yust use on signal hander for both signals.
void	signal_init()
{
    struct sigaction sa_sigint;
    struct sigaction sa_sigquit;

    sa_sigint.sa_handler = sigint_handler;
    sigemptyset(&sa_sigint.sa_mask);
    if (sigaction(SIGINT, &sa_sigint, NULL) == -1) {
        perror("sigaction");
        exit(EXIT_FAILURE);
    }
    sa_sigquit.sa_handler = SIG_IGN;
    sigemptyset(&sa_sigquit.sa_mask);
    if (sigaction(SIGQUIT, &sa_sigquit, NULL) == -1) {
        perror("sigaction");
        exit(EXIT_FAILURE);
    }
}

void    signal_ignore()
{
    struct sigaction sa;

    sa.sa_handler = SIG_IGN;
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGINT, &sa, NULL) == -1) {
        perror("sigaction");
        exit(EXIT_FAILURE);
    }
    if (sigaction(SIGQUIT, &sa, NULL) == -1) {
        perror("sigaction");
        exit(EXIT_FAILURE);
    }
}

void	signal_default()
{
    struct sigaction sa;

    sa.sa_handler = SIG_DFL;
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGINT, &sa, NULL) == -1) {
        perror("sigaction");
        exit(EXIT_FAILURE);
    }
    if (sigaction(SIGQUIT, &sa, NULL) == -1) {
        perror("sigaction");
        exit(EXIT_FAILURE);
    }
}
