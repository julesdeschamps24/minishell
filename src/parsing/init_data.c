/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_data.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:46:16 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:46:17 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "error.h"
#include "free.h"
#include "minishell.h"

static void	path_pointer(t_data *data)
{
	int	i;

	i = 0;
	while (data->env[i])
	{
		if (strncmp(data->env[i], "PATH=", 5) == 0)
		{
			data->path = data->env[i];
			return ;
		}
		i++;
	}
}

static bool	is_env(t_data *data, char **env)
{
	int	i;

	i = 0;
	if (env[i])
		i++;
	if (i > 0)
	{
		data->is_env = true;
		return (true);
	}
	data->is_env = false;
	data->is_unset = false;
	return (false);
}

static int	init_built_in(t_data *data)
{
	data->built_in_name = ft_split("cd/echo/env/exit/export/unset/env", '/');
	if (data->built_in_name == NULL)
	{
		error_msg(MEM_ALLOC_MSG, data, 1);
		return (1);
	}
	return (0);
}

int	init_data(t_data *data, char **env)
{
	int	i;

	i = 0;
	if (is_env(data, env) == false)
		return (0);
	data->env = malloc(sizeof(char *) * (ft_strvlen(env) + 1));
	if (!data->env)
		return (1);
	while (env[i])
	{
		data->env[i] = ft_strdup(env[i]);
		if (!data->env[i])
			return (1);
		i++;
	}
	data->env[i] = NULL;
	path_pointer(data);
	data->safe_env = data->env;
	return (init_built_in(data));
}
