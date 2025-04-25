#include "minishell.h"

void ft_wait_pid(t_tds* tds, t_data *data)
{
    if(tds == NULL)
        return;

    ft_wait_pid(tds->right_root, data);
    ft_wait_pid(tds->left_root, data);
    if(tds->pid != 0)
        waitpid(tds->pid, 0, 0);
}
