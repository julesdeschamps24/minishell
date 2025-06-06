/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:47:28 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:47:28 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "minishell.h"
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static void	int_handler(int signal)
{
	if (signal == SIGINT)
	{
		write(1, "\n", 1);
		rl_replace_line("", 0);
		rl_on_new_line();
		rl_redisplay();
	}
}

void	signal_init(void)
{
	struct sigaction	sa_int;
	struct sigaction	sa_quit;

	g_status_signal = 0;
	memset(&sa_int, 0, sizeof(sa_int));
	sa_int.sa_handler = int_handler;
	if (sigaction(SIGINT, &sa_int, NULL) == -1)
	{
		perror("sigaction(SIGINT)");
		exit(EXIT_FAILURE);
	}
	memset(&sa_quit, 0, sizeof(sa_int));
	sa_quit.sa_handler = SIG_IGN;
	sigemptyset(&sa_quit.sa_mask);
	sa_quit.sa_flags = 0;
	if (sigaction(SIGQUIT, &sa_quit, NULL) == -1)
	{
		perror("sigaction(SIGQUIT)");
		exit(EXIT_FAILURE);
	}
}

void heredoc_handler(int sig)
{
	write(2, "\n", 1);
	if(sig == SIGINT)
	{
		g_status_signal = 1;
		close(STDIN_FILENO);
	}
}

void sig_init_heredoc(void)
{
	struct sigaction	sa;
	memset(&sa, 0, sizeof(sa));
	sa.sa_handler = heredoc_handler;
	if (sigaction(SIGINT, &sa, NULL) == -1)
	{
		perror("sigaction(SIGINT)");
		exit(EXIT_FAILURE);
	}
}
