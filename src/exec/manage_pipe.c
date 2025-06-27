/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   manage_pipe.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 03:21:27 by judescha          #+#    #+#             */
/*   Updated: 2025/06/26 03:21:28 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

static int	first_left_cmd(t_tds *tds, t_data *data)
{
	int	pipe_fd[2];

	pipe(pipe_fd);
	tds->left_root->fd_r = tds->left_root->last_fd;
	tds->left_root->fd_w = pipe_fd[1];
	tds->left_root->fd_to_close = pipe_fd[0];
	tds_exec(tds->left_root, data);
	tds->pid_child = tds->left_root->pid_child;
	tds->left_root->pid_child = 0;
	close(pipe_fd[1]);
	if (tds->left_root->last_fd != -2)
		close(tds->left_root->last_fd);
	tds->last_fd = pipe_fd[0];
	return (0);
}

static int	right_cmd(t_tds *tds, t_data *data)
{
	int	pipe_fd[2];

	if (tds->first_pipe == false)
		pipe(pipe_fd);
	tds->right_root->fd_r = tds->last_fd;
	if (tds->first_pipe == false)
	{
		tds->right_root->fd_w = pipe_fd[1];
		tds->right_root->fd_to_close = pipe_fd[0];
	}
	tds_exec(tds->right_root, data);
	if (tds->first_pipe == false)
		close(pipe_fd[1]);
	if (tds->last_fd != -2)
		close(tds->last_fd);
	if (tds->first_pipe == false)
		tds->last_fd = pipe_fd[0];
	return (0);
}

static int	exec_cmd(t_tds *tds, t_data *data)
{
	if (tds->left_root->cat != IS_PIPE)
		first_left_cmd(tds, data);
	else if (tds->left_root->cat == IS_PIPE)
	{
		tds->last_fd = tds->left_root->last_fd;
		tds->pid_child = tds->left_root->right_root->pid_child;
	}
	if (tds->right_root)
		right_cmd(tds, data);
	return (0);
}

void	manage_pipe(t_tds *tds, t_data *data)
{
	update_following_pipe(tds);
	if (tds->left_root->cat == IS_PIPE)
		tds_exec(tds->left_root, data);
	exec_cmd(tds, data);
}
