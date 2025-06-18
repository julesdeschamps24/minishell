/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   manage_infile.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/18 03:43:45 by judescha          #+#    #+#             */
/*   Updated: 2025/06/18 03:43:45 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "error.h"
#include "expand.h"
#include "free.h"
#include "libft.h"
#include "minishell.h"
#include <stdio.h>
#include <stdlib.h>

char	*full_path(char *s, char *tmp)
{
	char	*path;

	if (s[0] != '/')
		path = ft_strjoin(tmp, s);
	else
		path = ft_strdup(s);
	return (path);
}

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
	path = full_path(tds->cmd, tmp);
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
