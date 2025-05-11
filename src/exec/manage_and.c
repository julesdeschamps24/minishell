#include "minishell.h"

void	manage_and(t_tds *tds, t_data *data)
{
	int pid;
	int status;

	tds->left_root->is_near_pipe = tds->is_near_pipe;
	tds_exec(tds->left_root, data);
	if(tds->left_root == IS_CMD)
	{
		if(tds->is_near_pipe == false && is_built_in(tds->left_root, data) == true)
			tds->code_exit = tds->left_root->code_exit;
		else
		{
			pid = waitpid(-1, &status, 0);
			WEXITSTATUS(status);
			tds->code_exit = status;
		}
	}
	else 
		tds->code_exit = tds->left_root->code_exit;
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
