/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd_cmd.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:42:18 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:42:20 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	pwd_cmd(t_tds *tds)
{
	char	path[PATH_MAX];

	if (!getcwd(path, PATH_MAX))
	{
		tds->code_exit = -1;
		return ;
	}
	ft_printf("%s\n", path);
	tds->code_exit = 0;
}
