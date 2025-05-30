#include "minishell.h"

void	manage_and(t_tds *tds, t_data *data)
{
	int pid;
	int status;

	tds_exec(tds->left_root,data);
	tds->code_exit = tds->left_root->code_exit;
	if(tds->code_exit == 0)
	{
			tds_exec(tds->right_root,data);
			tds->code_exit = tds->right_root->code_exit;
	}
}
