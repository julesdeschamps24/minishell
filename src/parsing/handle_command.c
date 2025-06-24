/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_command.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/18 03:47:45 by judescha          #+#    #+#             */
/*   Updated: 2025/06/18 03:47:45 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "free.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include <readline/chardefs.h>
#include <readline/history.h>
#include <stdlib.h>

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

int	handle_command(char *input, t_data *data, bool malloc)
{
	if (whitespace_only(input) == false)
		return (0);
	g_status_signal = 0;
	add_history(input);
	if (central_parsing(input, data, 0) == 0)
	{
		if (data->tds != NULL)
		{
			if (malloc == true)
				free(input);
			tds_exec(data->tds, data);
			data->exit_code = data->tds->code_exit;
			free_tds(data->tds);
		}
	}
	return (0);
}
