#include "minishell.h"

static void update_following_pipe(t_tds *tds, t_data *data)
{
	if(tds->is_first_pipe == 0)
	{
		if(tds->left_root->cat == IS_PIPE)
			tds->is_first_pipe = 1;
		tds->left_root->is_first_pipe = tds->is_first_pipe;
	}
	else if(tds->is_first_pipe == 1)
		tds->right_root->fd_w = tds->fd_w;
}

void	manage_pipe(t_tds *tds, t_data *data)
{
	int	fd[2];
	int pid;
	int status;

	update_following_pipe(tds, data);
	if (pipe(fd) == -1)
	{
		tds->code_exit = -1;
		return ;
	}
	tds->left_root->fd_w = fd[1];
	tds->right_root->fd_r = fd[0];
	tds->left_root->is_near_pipe = true;
	tds->right_root->is_near_pipe = true;
	tds->left_root->code_exit = tds->code_exit;
	tds->left_root->fd_to_close = fd[0];
	tds_exec(tds->left_root, data);
	pid = waitpid(-1, NULL, 0);
	close(fd[1]);
	// tds->code_exit = tds->left_root->code_exit;
	if(tds->code_exit == -1)
		return;
	tds->right_root->code_exit = tds->code_exit;
	tds->right_root->fd_to_close = fd[1];
	tds_exec(tds->right_root, data);
	pid = waitpid(-1, NULL, 0);
	tds->code_exit = tds->right_root->code_exit;
	close(fd[0]);
}
