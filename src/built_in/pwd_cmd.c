/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd_cmd.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:42:18 by adrouin           #+#    #+#             */
/*   Updated: 2025/06/27 16:34:38 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	pwd_cmd(t_data *data, t_tds *tds)
{
	char	path[PATH_MAX];

	if (!getcwd(path, PATH_MAX))
	{
		tds->code_exit = 1;
		return ;
	}
	if (data->pwd)
		free(data->pwd);
	data->pwd = ft_strdup(path);
	if (!data->pwd)
	{
		tds->code_exit = 1;
		return ;
	}
	ft_printf("%s\n", data->pwd);
	tds->code_exit = 0;
}
