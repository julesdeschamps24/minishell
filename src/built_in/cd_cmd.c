/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_cmd.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/18 17:55:55 by adrouin           #+#    #+#             */
/*   Updated: 2025/06/23 16:34:17 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "minishell.h"
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

static int	is_valid_directory(char *base_path, char *arg)
{
	struct stat	info;
	char		*tmp;
	char		*full_path;
	int			ret;

	ret = 1;
	if (base_path[ft_strlen(base_path) - 1] != '/')
	{
		tmp = ft_strjoin(base_path, "/");
		if (!tmp)
			return (1);
		full_path = ft_strjoin(tmp, arg);
		free(tmp);
	}
	else
		full_path = ft_strdup(base_path);
	if (!full_path)
		return (1);
	if (stat(full_path, &info) != 0)
		ret = 1;
	else if (S_ISDIR(info.st_mode) == 0)
	{
		printf("Not a directory\n");
		ret = 1;
	}
	else
		ret = 0;
	free(full_path);
	return (ret);
}

static int	update_env(t_data *data)
{
	int		i;
	char	*tmp;

	i = 0;
	while (data->env[i])
	{
		if (strncmp(data->env[i], "PWD=", 4) == 0)
		{
			free(data->env[i]);
			tmp = calloc(sizeof(char), ft_strlen(data->pwd) + 5);
			if (!tmp)
				return (1);
			ft_sprintf(tmp, "PWD=%s", data->pwd);
			data->env[i] = tmp;
		}
		if (strncmp(data->env[i], "OLDPWD=", 7) == 0)
		{
			free(data->env[i]);
			tmp = calloc(sizeof(char), ft_strlen(data->old_pwd) + 8);
			if (!tmp)
				return (1);
			ft_sprintf(tmp, "OLDPWD=%s", data->old_pwd);
			data->env[i] = tmp;
		}
		i++;
	}
	return (0);
}

static int	update_pwd_and_oldpwd(t_data *data, t_tds *tds, char path[PATH_MAX])
{
	if (getcwd(path, PATH_MAX) == NULL)
		return (1);
	if (data->old_pwd != NULL)
		free(data->old_pwd);
	data->old_pwd = ft_strdup(path);
	printf("%s\n", path);
	if (!data->old_pwd)
		return (1);
	if (is_valid_directory(path, tds->arg[1]))
		return (1);
	if (chdir(tds->arg[1]) == -1)
		return (1);
	if (getcwd(path, PATH_MAX) == NULL)
		return (1);
	if (data->pwd != NULL)
		free(data->pwd);
	data->pwd = ft_strdup(path);
	if (!data->pwd)
		return (1);
	if (update_env(data) == 1)
		return (1);
	return (0);
}

static int	update_is_path(t_data *data, t_tds *tds, char *path[PATH_MAX])
{
	if (is_valid_directory(tds->arg[1], tds->arg[1]))
		return (1);
	if (chdir(tds->arg[1]) == -1)
		return (1);
	if (getcwd(path, PATH_MAX) == NULL)
		return (1);
	if (data->old_pwd != NULL)
		free(data->old_pwd);
	data->old_pwd = ft_strdup(path);
	if (!data->old_pwd)
		return (1);
	if (data->pwd != NULL)
		free(data->pwd);
	data->pwd = ft_strdup(tds->arg[1]);
	if (!data->pwd)
		return (1);
	return (0);
}

void	cd_cmd(t_data *data, t_tds *tds)
{
	char	path[PATH_MAX];

	if (ft_strncmp("/home/", tds->arg[1], 6) == 0)
		update_is_path(data, tds, path);
	else if (update_pwd_and_oldpwd(data, tds, path) == 1)
	{
		tds->code_exit = 1;
		return ;
	}
	tds->code_exit = 0;
}
