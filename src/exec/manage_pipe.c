/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   manage_pipe.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:43:17 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/31 14:13:44 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <unistd.h>

static void	update_following_pipe(t_tds *tds)
{
	if (tds->is_first_pipe == 0)
	{
		if (tds->left_root->cat == IS_PIPE)
			tds->is_first_pipe = 1;
		tds->left_root->is_first_pipe = tds->is_first_pipe;
	}
	else if (tds->is_first_pipe == 1)
	{
		tds->right_root->fd_w = tds->fd_w;
		tds->left_root->is_first_pipe = tds->is_first_pipe;
	}
}

static int	take_pid(t_tds *tds)
{
	t_tds	*temp;
	int		pid;

	temp = tds;
	while (temp)
	{
		if (temp->cat == IS_CMD)
			pid = temp->pid_child;
		temp = temp->left_root;
	}
	return (pid);
}

void	manage_pipe(t_tds *tds, t_data *data)
{
	int	fd[2];
	int	pid;
	int	status_r;
	int	status_l;
	int	code_r;
	int	code_l;

	update_following_pipe(tds);
	if (pipe(fd) == -1)
	{
		tds->code_exit = -1;
		return ;
	}
	tds->left_root->fd_w = fd[1];
	tds->right_root->fd_r = fd[0];
	tds->left_root->is_near_pipe = true;
	tds->right_root->is_near_pipe = true;
	tds->left_root->fd_to_close = fd[0];
	tds->right_root->fd_to_close = fd[1];
	if (tds->left_root->cat == IS_PIPE)
	{
		close(fd[0]);
		close(fd[1]);
		tds_exec(tds->left_root, data);
	}
	tds_exec(tds->right_root, data);
	close(fd[1]);
	close(fd[0]);
	pid = waitpid(take_pid(tds->left_root), &status_l, 0);
	pid = waitpid(take_pid(tds->right_root), &status_r, 0);
	code_l = WEXITSTATUS(status_l);
	code_r = WEXITSTATUS(status_r);
	if (code_l != -1 && code_r != -1)
	{
		tds->code_exit = 0;
		return ;
	}
	if (code_l != 0)
		tds->code_exit = code_l;
	else
		tds->code_exit = code_r;
}
