/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection_dispatch.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 16:55:12 by judescha          #+#    #+#             */
/*   Updated: 2025/05/14 16:55:23 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "error.h"
#include "expand.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include "wildcards.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

int	redirection_dispatch(char *str, t_data *data, t_tds *tds)
{
	char	*expand_str;

	if (var_ambigous_checker(str, data, tds) == 1)
		return (-1);
	if (tds->is_ambigous == false)
	{
		expand_str = fill_str(str, size_full_str(str, data), data, NORMAL);
		if (!expand_str)
			return (-1);
		if (wildcard_in(expand_str) == true)
		{
			remove_quotes(expand_str, NORMAL, 0, 0);
			expand_str = wildcard_monitor(expand_str, tds);
			if (expand_str == NULL)
				return (-1);
			free(expand_str);
			return (0);
		}
		free(tds->cmd);
		tds->cmd = expand_str;
	}
	remove_quotes(tds->cmd, NORMAL, 0, 0);
	return (0);
}
