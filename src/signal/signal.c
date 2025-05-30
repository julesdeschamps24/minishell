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

#include "minishell.h"

static void	signal_handler(int signal)
{
	if (signal == SIGINT)
	{
		printf("\n");
		rl_replace_line("", 0);
		rl_on_new_line();
		rl_redisplay();
	}
	if (signal == SIGSEGV)
	{
		ft_printf_err("Segmentation fault\n");
		exit(11);
	}
	if (signal == SIGABRT)
		ft_printf("abort\n");
}

void	signal_init(void)
{
	signal(SIGINT, &signal_handler);
	signal(SIGSEGV, &signal_handler);
	signal(SIGABRT, &signal_handler);
}
