#include "minishell.h"

void	manage_and(t_tds *tds, t_data *data)
{
	int pid;
	int status;

	tds->left_root->is_near_pipe = tds->is_near_pipe;
	tds->left_root->code_exit = tds->code_exit;
	if(is_no_cmd(tds->left_root) == true)
	{
		tds_exec(tds->left_root,data);
		tds->code_exit = tds->left_root->code_exit;
	}
	else
	{
		tds->right_root->code_exit = tds->code_exit;
		tds_exec(tds->left_root, data);
		if(tds->left_root->cat == IS_CMD)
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
	}
	//////////////////DEUXIEME EXEC
	if(tds->code_exit == 0)
	{
		tds->right_root->code_exit = tds->code_exit;
		if(is_no_cmd(tds->right_root) == true)
		{
			tds_exec(tds->right_root,data);
			tds->code_exit = tds->right_root->code_exit;
		}
		else
		{
			tds_exec(tds->right_root, data);
			if(tds->right_root == IS_CMD)
			{
				if(tds->is_near_pipe == false && is_built_in(tds->right_root, data) == true)
					tds->code_exit = tds->right_root->code_exit;
				else
				{
					pid = waitpid(-1, &status, 0);
					WEXITSTATUS(status);
					tds->code_exit = status;
				}
			}
			else 
				tds->code_exit = tds->right_root->code_exit;
		}
	}
}
