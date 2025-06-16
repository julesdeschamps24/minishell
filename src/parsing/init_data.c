/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_data.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:46:16 by adrouin           #+#    #+#             */
/*   Updated: 2025/06/16 20:11:56 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "error.h"
#include "free.h"
#include "libft.h"
#include "minishell.h"
#include <stdio.h>
#include <stdlib.h>

void	path_pointer(t_data *data)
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

static int	fill_env_i(t_data *data)
{
	char		path[PATH_MAX];
	const char	*default_path = "/usr/local/bin:/usr/bin:/bin:/usr/sbin:/sbin";

	if (!getcwd(path, PATH_MAX))
		return (1);
	data->env = malloc(sizeof(char *) * 3);
	if (!data->env)
		return (1);
	data->env[0] = calloc(sizeof(char), (ft_strlen(path) + 5));
	if (!data->env[0])
		return (1);
	ft_sprintf(data->env[0], "PWD=%s", path);
	data->env[1] = calloc(ft_strlen(default_path) + 5 + 1, sizeof(char));
	if (!data->env[1])
		return (1);
	ft_sprintf(data->env[1], "PATH=%s", default_path);
	data->env[2] = NULL;
	return (0);
}

int	init_data(t_data *data, char **env, int i)
{
	if (env[0] == NULL)
	{
		if (fill_env_i(data) == 1)
			return (1);
	}
	else
	{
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
	}
	path_pointer(data);
	data->safe_env = data->env;
	return (init_built_in(data));
}
