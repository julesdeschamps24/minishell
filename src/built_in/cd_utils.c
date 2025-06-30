/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/23 18:26:08 by adrouin           #+#    #+#             */
/*   Updated: 2025/06/27 17:05:54 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	change_env_pwd(t_data *data, int i)
{
	char	*tmp;

	if (ft_strncmp(data->env[i], "PWD=", 4) == 0)
	{
		free(data->env[i]);
		tmp = ft_strjoin("PWD=", data->pwd);
		if (!tmp)
			return (1);
		data->env[i] = ft_strdup(tmp);
		free(tmp);
		if (!data->env[i])
			return (1);
	}
	return (0);
}

int	change_env_oldpwd(t_data *data, int i)
{
	char	*tmp;

	if (ft_strncmp(data->env[i], "OLDPWD=", 7) == 0)
	{
		free(data->env[i]);
		tmp = ft_strjoin("OLDPWD=", data->old_pwd);
		if (!tmp)
			return (1);
		data->env[i] = ft_strdup(tmp);
		free(tmp);
		if (!data->env[i])
			return (1);
	}
	return (0);
}

int	check_stat(char *full_path, int ret)
{
	struct stat	info;

	if (stat(full_path, &info) != 0)
		ret = 1;
	else if (S_ISDIR(info.st_mode) == 0)
	{
		printf("Not a directory\n");
		ret = 1;
	}
	else
		ret = 0;
	return (ret);
}

static	int	change_oldpwd(char path[PATH_MAX], t_data *data)
{
	if (getcwd(path, PATH_MAX) == NULL)
		return (1);
	if (data->old_pwd != NULL)
		free(data->old_pwd);
	data->old_pwd = ft_strdup(path);
	if (!data->old_pwd)
		return (1);
	return (0);
}

int	set_home(t_data *data, char path[PATH_MAX])
{
	int	i;

	i = 0;
	if (change_oldpwd(path, data) == 1)
		return (1);
	while (data->env[i])
	{
		if (ft_strncmp("HOME=", data->env[i], 5) == 0)
			break ;
		i++;
	}
	if (chdir(data->env[i] + 5) == -1)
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
