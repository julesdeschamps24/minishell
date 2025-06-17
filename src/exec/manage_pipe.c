#include "minishell.h"
#include <stdio.h>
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
		if (tds->left_root->cat == IS_CMD)
		{
			tds->left_root->last_fd = tds->fd_w;
		}
		tds->right_root->fd_w = tds->fd_w;
		tds->left_root->is_first_pipe = tds->is_first_pipe;
	}
}

static void	return_code(t_tds *tds)
{
	t_tds	*temp;
	int		pid;
	int		status_r;
	int		code_r;

	temp = tds->right_root;
	while (temp)
	{
		if (temp->cat != IS_CMD)
		{
			if (temp->code_exit != 0)
			{
				tds->code_exit = temp->code_exit;
				return ;
			}
		}
		if (temp->cat == IS_CMD)
			pid = temp->pid_child;
		temp = temp->left_root;
	}
	waitpid(pid, &status_r, 0);
	code_r = WEXITSTATUS(status_r);
	if (WIFSIGNALED(status_r) && WTERMSIG(status_r) == SIGINT)
	{
		write(1, "\n", 1);
		tds->code_exit = 130;
	}
	else if(WIFSIGNALED(status_r) && WTERMSIG(status_r) == SIGQUIT)
	{
		write(1, "Quit\n", 5);
		tds->code_exit = 131;
	}
	else
		tds->code_exit = code_r;
}

void	manage_pipe(t_tds *tds, t_data *data)
{
	int	fd[2];

	update_following_pipe(tds);
	if (pipe(fd) == -1)
	{
		tds->code_exit = -1;
		return ;
	}
	tds->left_root->fd_w = fd[1];
	tds->right_root->fd_r = fd[0];
	tds->left_root->fd_to_close = fd[0];
	tds->right_root->fd_to_close = fd[1];
	tds_exec(tds->left_root, data);
	tds_exec(tds->right_root, data);
	close(fd[1]);
	close(fd[0]);
	return_code(tds);
}
