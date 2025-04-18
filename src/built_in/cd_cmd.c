 /* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_cmd.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/23 01:11:45 by adrouin           #+#    #+#             */
/*   Updated: 2025/03/23 01:14:10 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void cd_cmd(t_data *data, t_tds *tds)
{
	int dir;
	char *path[PATH_MAX];

	getcwd(data->old_pdw, PATH_MAX);
	if(data->old_pdw == NULL)
			return(0);
	dir = chdir(tds->arg[1]);
	if(dir == -1)
	{
		data->exit_code = 1;
	}
	if(dir == 0)
	{
		data->exit_code = 0;
		if(getcwd(path, PATH_MAX) == NULL)
			return(0);
		data->pwd = ft_strdup(path);
		if(data->pwd == NULL)
			return(0);
	}
}
