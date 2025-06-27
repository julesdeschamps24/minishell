/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   update_fd.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:43:31 by adrouin           #+#    #+#             */
/*   Updated: 2025/06/27 17:02:11 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "minishell.h"
#include "free.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static int	change_inf_out(t_tds *tds)
{
	if (tds->infile)
	{
		tds->fd_r = open(tds->infile, O_RDONLY | S_IRUSR | S_IWUSR);
		if (tds->fd_r == -1)
		{
			perror(tds->infile);
			return (false);
		}
	}
	if (tds->outfile)
	{
		if (tds->is_append == true)
			tds->fd_w = open(tds->outfile, O_WRONLY | O_CREAT | O_APPEND, 0644);
		else
			tds->fd_w = open(tds->outfile, O_WRONLY | O_CREAT,
					S_IRUSR | S_IWUSR);
		if (tds->fd_w == -1)
		{
			perror(tds->outfile);
			return (false);
		}
	}
	return (true);
}

bool	change_fd(t_tds *tds)
{
	if (change_inf_out(tds) == false)
	{
		free_tds(tds);
		return (false);
	}
	if (tds->fd_w != -2)
	{
		dup2(tds->fd_w, STDOUT_FILENO);
		close(tds->fd_w);
		free(tds->outfile);
		tds->outfile = NULL;
	}
	if (tds->fd_r != -2)
	{
		dup2(tds->fd_r, STDIN_FILENO);
		close(tds->fd_r);
		if (tds->is_here_doc == true)
			unlink(tds->infile);
		free(tds->infile);
		tds->infile = NULL;
	}
	return (true);
}

void	exit_close(t_tds *tds, int stdin, int stdout)
{
	if (ft_strcmp(tds->cmd, "exit") == 0)
	{
		dup2(stdin, STDIN_FILENO);
		dup2(stdout, STDOUT_FILENO);
		close(stdin);
		close(stdout);
	}
}
