#include "minishell.h"

void	ft_wait_pid(t_tds *tds, t_data *data)
{
	if (tds == NULL)
		return ;
	if (tds->pid != 0)
		waitpid(-1, 0, 0);
	ft_wait_pid(tds->right_root, data);
	ft_wait_pid(tds->left_root, data);
}
