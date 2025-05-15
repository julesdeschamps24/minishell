#include "minishell.h"

void	ft_wait_pid(t_tds *tds, t_data *data)
{
	(void) data;
	int status;
	int pid;

	if (tds == NULL)
		return ;
	if (tds->pid != 0)
		waitpid(-1, 0, 0);
	// ft_wait_pid(tds->right_root, data);
	// ft_wait_pid(tds->left_root, data);
	//le processus avec le pid le plus eleve est le dernier a etre lance
	pid = waitpid(-1, &status, 0);
	WEXITSTATUS(status);
}
