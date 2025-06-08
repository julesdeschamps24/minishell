/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ambigous_checker.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:43:47 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:43:48 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "error.h"
#include "expand.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include "wildcards.h"
#include <stdio.h>

static int	is_var_splited(t_data *data, int var_loc, int name_size)
{
	int		i;
	char	*tmp;

	i = 0;
	tmp = ft_strdup(&data->env[var_loc][name_size]);
	if (tmp == NULL)
		return (1);
	while (tmp[i])
	{
		if (ft_isspace(tmp[i]))
		{
			free(tmp);
			return (2);
		}
		i++;
	}
	free(tmp);
	return (0);
}

static int	is_ambigous(t_tds *tds)
{
	bool	amb;

	if ((tds->cmd[0] != '\"' && tds->cmd[1] == '$') || tds->cmd[0] == '$')
		amb = true;
	else
		amb = false;
	if (amb == true)
	{
		tds->code_exit = 1;
		tds->is_ambigous = true;
	}
	return (0);
}

int	var_ambigous_checker(char *str, t_data *data, t_tds *tds)
{
	int	i;
	int	result;
	int	var_loc;

	i = 0;
	while (str[i])
	{
		if (str[i] == '$' && (size_t)ft_strchr("\'\"?\0", str[i + 1]) == 0)
		{
			var_loc = which_var(&str[i + 1], data, name_size(&str[i]));
			if (var_loc == -1)
				return (is_ambigous(tds));
			result = is_var_splited(data, var_loc, name_size(&str[i]));
			if (result == 2)
			{
				tds->code_exit = 1;
				tds->is_ambigous = true;
			}
			if (result == 1)
				return (1);
		}
		i++;
	}
	return (0);
}
