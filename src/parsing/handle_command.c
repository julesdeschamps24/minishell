/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_command.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:46:11 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:50:49 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "free.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include <readline/chardefs.h>
#include <readline/history.h>

static bool	whitespace_only(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (ft_isspace(str[i]) == 0)
			return (true);
		i++;
	}
	return (false);
}

int	handle_command(char *input, t_data *data)
{
	if (whitespace_only(input) == false)
		return (0);
	if (central_parsing(input, data, 0) == 0)
	{
		if (data->tds != NULL)
		{
			tds_exec(data->tds, data);
			data->exit_code = data->tds->code_exit;
			free_tds(data->tds);
		}
	}
	add_history(input);
	free(input);
	return (0);
}
