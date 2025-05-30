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

#include "minishell.h"
#include "free.h"
#include "tokenization.h"
#include <readline/history.h>

int	prompt_display(t_data *data)
{
	char	*input;
	int		exit_code;

	while (1)
	{
		input = readline("[minishell] > ");
		if (!input || input == NULL)
		{
			if (input == NULL)
				printf("exit\n");
			break ;
		}
		handle_command(input, data);
	}
	clear_history();
	exit_code = data->exit_code;
	free_data(data);
	return (exit_code);
}
