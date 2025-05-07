#include "minishell.h"

void manage_append(t_tds *tds, t_data *data)
{

}


void	manage_pipe(t_tds *tds, t_data *data)
{
	int	fd[2];

	// TO DOgerer les redir juste avant
	if (pipe(fd) == -1)
		return ;
	tds->left_root->fd_w = fd[1];
	tds->right_root->fd_r = fd[0];
	tds->left_root->is_near_pipe = true;
	tds->right_root->is_near_pipe = true;
	tds_exec(tds->left_root, data);
	tds_exec(tds->right_root, data);
	close(fd[0]);
	close(fd[1]);
}

void	manage_or(t_tds *tds, t_data *data)
{
	int pid;
	int status;

	tds_exec(tds->left_root, data);
	pid = waitpid(-1, &status, 0);
	WEXITSTATUS(status);
	tds->code_exit = status;
	if (tds->code_exit)
		tds_exec(tds->right_root, data);
	return ;
}

void	manage_and(t_tds *tds, t_data *data)
{
	int pid;
	int status;

	tds->left_root->is_near_pipe = tds->is_near_pipe;
	tds_exec(tds->left_root, data);
	if(tds->is_near_pipe == false && is_built_in(tds->left_root, data) == true)
		tds->code_exit = tds->left_root->code_exit;
	else
	{
		pid = waitpid(-1, &status, 0);
		WEXITSTATUS(status);
		tds->code_exit = status;
	}
	if(tds->code_exit == 127 || tds->code_exit == 0)
	{
		tds_exec(tds->right_root, data);
		if(tds->is_near_pipe == false)
			tds->code_exit = tds->right_root->code_exit;
		else
		{
		pid = waitpid(-1, &status, 0);
		WEXITSTATUS(status);
		tds->right_root->code_exit = status;
		}
		tds->code_exit = tds->right_root->code_exit;
	}
}
