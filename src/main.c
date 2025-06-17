/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:47:32 by adrouin           #+#    #+#             */
/*   Updated: 2025/06/03 22:53:02 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "error.h"
#include "free.h"
#include "minishell.h"

int	g_status_signal = 0;

int	main(int ac, char **av, char **env)
{
	t_data	*data;
	int		code;

	(void)av;
	if (ac != 1)
		return (error_msg(ARG_NUMBER, NULL, 0));
	rl_catch_signals = 0;
	rl_catch_sigwinch = 0;
	signal_init(0);
	data = ft_calloc(sizeof(t_data), 1);
	if (!data)
		return (1);
	if (init_data(data, env, 0) == 1)
		return (error_msg(MEM_ALLOC_MSG, data, 1));
	code = prompt_display(data);
	return (code);
}
