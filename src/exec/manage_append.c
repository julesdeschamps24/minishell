/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   manage_append.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:42:53 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 18:26:29 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <stdio.h>

void	update_cmd_open_flag(t_tds *tds)
{
	tds->left_root->is_append = true;
	if (tds->left_root && (tds->left_root->cat == IS_INFILE
			|| tds->left_root->cat == IS_HEREDOC))
		tds = tds->left_root;
	while (tds->left_root && (tds->cat == IS_INFILE || tds->cat == IS_HEREDOC))
	{
		tds->left_root->is_append = true;
		tds = tds->left_root;
	}
}

static void	update_append(t_tds *tds)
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
	fd = open(path, O_WRONLY | O_CREAT | O_APPEND, 0644);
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

void	manage_append(t_tds *tds, t_data *data)
{
	if (expand_monitoring(tds, data) == 1)
		return ;
	update_append(tds);
}
