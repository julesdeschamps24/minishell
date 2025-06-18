/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_cmd.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/18 17:55:55 by adrouin           #+#    #+#             */
/*   Updated: 2025/06/18 18:00:43 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	update_pwd_and_oldpwd(t_data *data, t_tds *tds, char path[PATH_MAX])
{
	struct stat	info;
	char		*tmp;
	char		*tmp_t;

	if (getcwd(path, PATH_MAX) == NULL)
		return (1);
	if (data->old_pwd)
		free(data->old_pwd);
	data->old_pwd = ft_strdup(path);
	if (data->old_pwd == NULL)
		return (1);
	tmp = ft_strdup(path);
	tmp_t = ft_strjoin(tmp, "/");
	free(tmp);
	tmp = ft_strjoin(tmp_t, tds->arg[1]);
	free(tmp_t);
	if (stat(tmp, &info) != 0)
	{
		free(tmp);
		return (1);
	}
	if (S_ISDIR(info.st_mode) == 0)
	{
		free(tmp);
		printf("Not a directory\n");
		return (1);
	}
	if (chdir(tds->arg[1]) == -1)
		return (1);
	if (getcwd(path, PATH_MAX) == NULL)
		return (1);
	if (data->pwd)
		free(data->pwd);
	data->pwd = ft_strdup(path);
	if (data->pwd == NULL)
		return (1);
	return (0);
}

void	cd_cmd(t_data *data, t_tds *tds)
{
	char	path[PATH_MAX];

	if (update_pwd_and_oldpwd(data, tds, path) == 1)
	{
		tds->code_exit = 1;
		return ;
	}
	tds->code_exit = 0;
}
