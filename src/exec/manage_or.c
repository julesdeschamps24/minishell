#include "minishell.h"
#include <stdio.h>

static void	get_code_exit(t_tds *tds, int nb)
{
	int	pid;
	int	status;

	if (tds->is_near_pipe == true && nb == 0)
		tds->code_exit = tds->left_root->code_exit;
	else if (tds->is_near_pipe == false && nb == 0)
	{
		pid = waitpid(-1, &status, 0);
		WEXITSTATUS(status);
		tds->code_exit = status;
	}
	else if (tds->is_near_pipe == true && nb == 1)
		tds->code_exit = tds->right_root->code_exit;
	else if (tds->is_near_pipe == false && nb == 1)
	{
		pid = waitpid(-1, &status, 0);
		WEXITSTATUS(status);
		tds->code_exit = status;
	}
}

void	manage_or(t_tds *tds, t_data *data)
{
	tds->left_root->code_exit = tds->code_exit;
	tds_exec(tds->left_root, data);
	if (is_no_cmd(tds->left_root) == true)
		tds->code_exit = tds->left_root->code_exit;
	else
		get_code_exit(tds, 0);
	if (tds->code_exit == -1)
		return ;
	if (tds->code_exit != 0)
	{
		tds->right_root->code_exit = tds->code_exit;
		tds_exec(tds->right_root, data);
		if (is_no_cmd(tds->right_root) == true)
			tds->code_exit = tds->right_root->code_exit;
		else
			get_code_exit(tds, 1);
	}
}
