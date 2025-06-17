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
		rl_replace_line("", 0);
		write(1, "\n", 1);
		rl_on_new_line();
		rl_redisplay();
	}
}

void	heredoc_handler(int sig)
{
	if (sig == SIGINT)
	{
		write(1, "\n", 1);
		g_status_signal = 1;
		close(STDIN_FILENO);
	}
}

void	sig_init_heredoc(void)
{
	struct sigaction	sa;

	memset(&sa, 0, sizeof(sa));
	sa.sa_handler = heredoc_handler;
	if (sigaction(SIGINT, &sa, NULL) == -1)
	{
		perror("sigaction");
		exit(EXIT_FAILURE);
	}
}

void	reset_signals_child(void)
{
	struct sigaction	sa;

	memset(&sa, 0, sizeof(sa));
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sa.sa_handler = SIG_DFL;
	if (sigaction(SIGINT, &sa, NULL) == -1 || sigaction(SIGQUIT, &sa, NULL) ==
		-1)
	{
		perror("sigaction");
		exit(EXIT_FAILURE);
	}
}

void	parent_sigint_control(int enable)
{
	static struct sigaction	old_act;
	struct sigaction		sa;

	if (enable == 0)
	{
		memset(&sa, 0, sizeof(sa));
		sa.sa_handler = SIG_IGN;
		sigemptyset(&sa.sa_mask);
		sa.sa_flags = 0;
		if (sigaction(SIGINT, &sa, &old_act) == -1)
		{
			perror("sigaction");
			exit(EXIT_FAILURE);
		}
	}
	else
	{
		if (sigaction(SIGINT, &old_act, NULL) == -1)
		{
			perror("sigaction");
			exit(EXIT_FAILURE);
		}
	}
}

void	signal_init(int mode)
{
	struct sigaction	sa;

	g_status_signal = 0;
	memset(&sa, 0, sizeof(sa));
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART;
	if (mode == 0)
	{
		sa.sa_handler = int_handler;
		if (sigaction(SIGINT, &sa, NULL) == -1)
		{
			perror("sigaction(SIGINT)");
			exit(EXIT_FAILURE);
		}
		sa.sa_handler = SIG_IGN;
		if (sigaction(SIGQUIT, &sa, NULL) == -1)
		{
			perror("sigaction(SIGQUIT)");
			exit(EXIT_FAILURE);
		}
	}
	else if (mode == 1)
	{
		sa.sa_flags = 0;
		sa.sa_handler = heredoc_handler;
		if (sigaction(SIGINT, &sa, NULL) == -1)
		{
			perror("sigaction(SIGINT) heredoc");
			exit(EXIT_FAILURE);
		}
		sa.sa_handler = SIG_IGN;
		if (sigaction(SIGQUIT, &sa, NULL) == -1)
		{
			perror("sigaction(SIGQUIT) heredoc");
			exit(EXIT_FAILURE);
		}
	}
}
