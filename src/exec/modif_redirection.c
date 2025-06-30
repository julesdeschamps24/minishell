/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   modif_redirection.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/18 03:44:32 by judescha          #+#    #+#             */
/*   Updated: 2025/06/18 03:44:32 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "minishell.h"
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void	update_outfile_ass(t_tds *tds, t_tds *last)
{
	if (last->left_root)
	{
		if (last->left_root->outfile)
		{
			free(last->left_root->outfile);
			last->left_root->outfile = NULL;
		}
		if (last->left_root->fd_w != -2)
		{
			close(last->left_root->fd_w);
			last->left_root->fd_w = -2;
		}
		last->left_root->outfile = ft_strdup(tds->cmd);
		if (tds->cat == IS_APPEND)
			tds->left_root->is_append = true;
		else
			tds->left_root->is_append = false;
	}
}

static bool	heredoc_last_infile(t_tds *tds, t_tds *start)
{
	while (start)
	{
		if ((start->cat == IS_INFILE || start->cat == IS_HEREDOC)
			&& tds != start)
			return (false);
		else if (start == tds)
			return (true);
		start = start->left_root;
	}
	return (false);
}

static void	destroy_heredoc(t_tds *tds)
{
	close(tds->fd_r);
	unlink(tds->infile);
	free(tds->infile);
}

void	update_infile_ass(t_tds *tds, t_tds *last, t_tds *start)
{
	if (last->left_root)
	{
		if (last->left_root->fd_r != -2)
		{
			close(last->left_root->fd_r);
			last->left_root->fd_r = -2;
		}
		if (last->left_root->infile)
		{
			free(last->left_root->infile);
			last->left_root->infile = NULL;
		}
		if (tds->cat == IS_INFILE)
			last->left_root->infile = ft_strdup(tds->cmd);
		else if (heredoc_last_infile(tds, start) == true)
		{
			last->left_root->infile = tds->infile;
			last->left_root->is_here_doc = true;
		}
		else if (tds->cat == IS_HEREDOC)
			destroy_heredoc(tds);
	}
	else if (tds->cat == IS_HEREDOC)
		destroy_heredoc(tds);
}
