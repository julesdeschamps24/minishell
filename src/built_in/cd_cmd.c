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

void	cd_cmd(t_data *data, t_tds *tds)
{
	int		dir;
	char	path[PATH_MAX];

	if (getcwd(path, PATH_MAX) == NULL)
	{
		tds->code_exit = -1;
		return ;
	}
	data->old_pwd = ft_strdup(path);
	if (data->old_pwd == NULL)
	{
		tds->code_exit = -1;
		return ;
	}
	dir = chdir(tds->arg[1]);
	if (dir == -1)
	{
		tds->code_exit = -1;
		return ;
	}
	else if (dir == 0)
	{
		if (getcwd(path, PATH_MAX) == NULL)
		{
			tds->code_exit = -1;
			return ;
		}
		data->pwd = ft_strdup(path);
		if (data->pwd == NULL)
		{
			tds->code_exit = -1;
			return ;
		}
		tds->code_exit = 0;
		return ;
	}
}
