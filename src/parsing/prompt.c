/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prompt.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:46:35 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:46:37 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "free.h"
#include "minishell.h"
#include "tokenization.h"
#include <readline/history.h>

int	prompt_display(t_data *data)
{
	char	*input;
	int		exit_code;

	while (1)
	{
		signal_init(0);
		input = readline("[minishell] > ");
		if (g_status_signal != 0)
			data->exit_code = 130;
		if (input == NULL)
		{
			write(2, "exit\n", 5);
			break ;
		}
		handle_command(input, data, false);
		free(input);
	}
	clear_history();
	exit_code = data->exit_code;
	free_data(data);
	return (exit_code);
}
