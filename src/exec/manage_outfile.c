/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   manage_outfile.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:43:13 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:55:31 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <stdio.h>
#include <stdlib.h>

static void	update_outfile(t_tds *tds)
{
	int		fd;
	char	max_path[PATH_MAX];
	char	*path;
	char	*tmp;

	if (getcwd(max_path, PATH_MAX) == NULL)
	{
		tds->code_exit = -1;
		return ;
	}
	tmp = ft_strjoin(max_path, "/");
	path = ft_strjoin(tmp, tds->cmd);
	free(tmp);
	fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	free(path);
	if (fd == -1)
	{
		perror(tds->cmd);
		tds->code_exit = 1;
		return ;
	}
	tds->code_exit = 0;
	close(fd);
	return ;
}

void	manage_outfile(t_tds *tds, t_data *data)
{
	if (expand_monitoring(tds, data) == 1)
		return ;
	update_outfile(tds);
}
