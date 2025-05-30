/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   additional_expand_data.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:43:37 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:43:41 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "expand.h"
#include "tokenization.h"

static bool	check_heredoc_quotes(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if ((size_t)ft_strchr("\'\"", str[i]) != 0)
		{
			return (false);
		}
		i++;
	}
	return (true);
}

static bool	check_exit_code(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '$')
		{
			if (str[i + 1] == '?')
				return (true);
		}
		i++;
	}
	return (false);
}

void	additional_tds_data(t_tds *tds)
{
	int	i;

	i = 0;
	if (tds->cat == IS_CMD)
	{
		while (tds->arg[i] != NULL)
		{
			if (check_exit_code(tds->arg[i]) == true)
				tds->is_exit = true;
			i++;
		}
	}
	if (tds->cat != IS_HEREDOC)
		tds->is_exit = check_exit_code(tds->cmd);
	else
		tds->heredoc_expand = check_heredoc_quotes(tds->cmd);
}
