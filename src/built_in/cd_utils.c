/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/23 18:26:08 by adrouin           #+#    #+#             */
/*   Updated: 2025/06/23 18:39:51 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	change_env_pwd(t_data *data, int i)
{
	char	*tmp;

	if (strncmp(data->env[i], "PWD=", 4) == 0)
	{
		free(data->env[i]);
		tmp = calloc(sizeof(char), ft_strlen(data->pwd) + 5);
		if (!tmp)
			return (1);
		ft_sprintf(tmp, "PWD=%s", data->pwd);
		data->env[i] = tmp;
	}
	return (0);
}

int	change_env_oldpwd(t_data *data, int i)
{
	char	*tmp;

	if (strncmp(data->env[i], "OLDPWD=", 7) == 0)
	{
		free(data->env[i]);
		tmp = calloc(sizeof(char), ft_strlen(data->old_pwd) + 8);
		if (!tmp)
			return (1);
		ft_sprintf(tmp, "OLDPWD=%s", data->old_pwd);
		data->env[i] = tmp;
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
