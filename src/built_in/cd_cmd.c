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

//FONCTIONNE UNIQUEMENT AVEC LE PATH

bool update_dir(t_data *data)
{
	char path[PATH_MAX];

	data->oldpwd_ptr->str = ft_strdup(data->pwd_ptr->str);
	if(data->oldpwd_ptr->str == NULL)
		return(0);
	if(getcwd(path, PATH_MAX) == NULL)
		data->pwd_ptr->str = ft_strjoin("PWD=", path);
	if(!data->pwd_ptr->str)
		return(0);
	return(1);
}

bool is_only_path(char *str)
{
	int i;
	char **args;

	if(!str)
		return(FALSE);
	args = ft_split_space(str);
	i = 0;
	while(args[i])
		i++;
	if(i!= 1);
		return(FALSE);
	return(TRUE);
}

void cd_cmd(t_data *data, char *str)
{
	int dir;

    if(is_only_path == TRUE)
	{
		dir = chdir(str);
		if(dir == -1)
		{
			data->exit_code = 1;
		}
		if(dir == 0)
		{
			data->exit_code = 0;
			if(!update_dir(data))
				return(-1);
		}
		return(data->exit_code);		
	}
	return(1);
}
