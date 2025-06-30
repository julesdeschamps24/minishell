/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_empty_var.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 17:27:46 by judescha          #+#    #+#             */
/*   Updated: 2025/06/30 17:27:47 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "error.h"
#include "expand.h"
#include "free.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include "wildcards.h"
#include <stdio.h>
#include <stdlib.h>

static void	split_args(t_tds *tds, char *env)
{
	int		i;
	bool	letter;

	i = 0;
	letter = false;
	while (env[i])
	{
		if (letter == false && ft_isspace(env[i]) == false)
			letter = true;
		if (env[i] == ' ' && letter == true)
		{
			free_s_array(tds->arg);
			tds->arg = ft_split(env, ' ');
			if (tds->arg == NULL)
				return ;
			break ;
		}
		i++;
	}
}

static void	find_var(t_tds *tds, t_data *data)
{
	int	i;
	int	name;

	i = 0;
	name = name_size(tds->cmd);
	while (data->env[i])
	{
		if (ft_strncmp(&tds->cmd[1], data->env[i], (name - 1)) == 0
			&& data->env[i][name - 1] == '=')
			break ;
		i++;
	}
	if (data->env[i] != NULL)
		split_args(tds, &data->env[i][name]);
}

void	check_arg(t_tds *tds, t_data *data)
{
	bool	end_flag;
	int		i;

	i = 0;
	end_flag = true;
	while (tds->arg[i] && end_flag == true)
	{
		var_ambigous_checker(tds->arg[i], data, tds);
		if (tds->is_ambigous == false)
			end_flag = false;
		i++;
	}
	if (end_flag == true)
	{
		free_s_array(tds->arg);
		tds->arg = NULL;
		return ;
	}
	find_var(tds, data);
}
