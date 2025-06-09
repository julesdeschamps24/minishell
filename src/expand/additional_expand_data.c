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
#include "expand.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include <stdio.h>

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

static void	is_empty(t_tds *tds)
{
	int	i;

	i = 1;
	while (tds->cmd[i])
	{
		if (ft_strchr("\'\"$?", tds->cmd[i]))
			return ;
		i++;
	}
	if (i > 1)
		tds->is_ambigous = true;
}

void	additional_tds_data(t_tds *tds, t_data *data)
{
	int	i;

	i = 0;
	if (tds->cat == IS_CMD)
	{
		if (tds->cmd[0] == '$' && ft_strvlen(tds->arg) == 1)
		{
			if (which_var(&tds->cmd[1], data, name_size(&tds->cmd[0])) == -1)
				is_empty(tds);
		}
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
