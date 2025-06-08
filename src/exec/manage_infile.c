/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   manage_infile.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:43:00 by adrouin           #+#    #+#             */
/*   Updated: 2025/06/06 18:50:50 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "error.h"
#include "expand.h"
#include "free.h"
#include "libft.h"
#include "minishell.h"
#include <stdio.h>
#include <stdlib.h>

static void	get_infile(t_tds *tds)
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
	fd = open(path, O_RDONLY);
	free(path);
	if (fd == -1)
	{
		perror(tds->cmd);
		tds->code_exit = 1;
		return ;
	}
	close(fd);
	tds->code_exit = 0;
	return ;
}

void	manage_infile(t_tds *tds, t_data *data)
{
	if (expand_monitoring(tds, data) == 1)
		return ;
	get_infile(tds);
}
