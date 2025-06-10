/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_cmd.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:40:48 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:40:50 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	update_pwd_and_oldpwd(t_data *data, t_tds *tds, char path[PATH_MAX])
{
	if (getcwd(path, PATH_MAX) == NULL)
		return (-1);
	data->old_pwd = ft_strdup(path);
	if (data->old_pwd == NULL)
		return (-1);
	if (chdir(tds->arg[1]) == -1)
		return (-1);
	if (getcwd(path, PATH_MAX) == NULL)
		return (-1);
	data->pwd = ft_strdup(path);
	if (data->pwd == NULL)
		return (-1);
	return (0);
}

void	cd_cmd(t_data *data, t_tds *tds)
{
	char	path[PATH_MAX];

	if (update_pwd_and_oldpwd(data, tds, path) == -1)
	{
		tds->code_exit = -1;
		return ;
	}
	tds->code_exit = 0;
}
