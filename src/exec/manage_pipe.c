#include "minishell.h"

void	manage_pipe(t_tds *tds, t_data *data)
{
	int	fd[2];

	if (pipe(fd) == -1)
	{
		tds->code_exit = -1;
		return ;
	}
	tds->left_root->fd_w = fd[1];
	tds->right_root->fd_r = fd[0];
	tds->left_root->is_near_pipe = true;
	tds->right_root->is_near_pipe = true;
	tds_exec(tds->left_root, data);
	tds->code_exit = tds->left_root->code_exit;
	if(tds->code_exit == -1)
		return;
	tds_exec(tds->right_root, data);
	tds->code_exit = tds->right_root->code_exit;
	close(fd[0]);
	close(fd[1]);
}