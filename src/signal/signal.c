/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/18 03:52:12 by judescha          #+#    #+#             */
/*   Updated: 2025/06/18 03:52:12 by judescha         ###   ########.fr       */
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
		g_status_signal = 1;
		rl_replace_line("", 0);
		write(1, "^C\n", 3);
		rl_on_new_line();
		rl_redisplay();
	}
}

static void	heredoc_handler(int sig)
{
	if (sig == SIGINT)
	{
		write(1, "^C", 2);
		g_status_signal = 1;
		close(STDIN_FILENO);
	}
}

void	parent_sigint_control(void)
{
	struct sigaction	sa;

	memset(&sa, 0, sizeof(sa));
	sigemptyset(&sa.sa_mask);
	sa.sa_handler = SIG_IGN;
	sa.sa_flags = 0;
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

void	shell_mode(struct sigaction sa)
{
	sa.sa_handler = int_handler;
	if (sigaction(SIGINT, &sa, NULL) == -1)
	{
		perror("sigaction");
		exit(EXIT_FAILURE);
	}
	sa.sa_handler = SIG_IGN;
	if (sigaction(SIGQUIT, &sa, NULL) == -1)
	{
		perror("sigaction");
		exit(EXIT_FAILURE);
	}
}

void	signal_init(int mode)
{
	struct sigaction	sa;

	memset(&sa, 0, sizeof(sa));
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART;
	if (mode == 0)
		shell_mode(sa);
	else if (mode == 1)
	{
		sa.sa_flags = 0;
		sa.sa_handler = heredoc_handler;
		if (sigaction(SIGINT, &sa, NULL) == -1)
		{
			perror("sigaction");
			exit(EXIT_FAILURE);
		}
		sa.sa_handler = SIG_IGN;
		if (sigaction(SIGQUIT, &sa, NULL) == -1)
		{
			perror("sigaction");
			exit(EXIT_FAILURE);
		}
	}
}
