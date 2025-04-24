#include "minishell.h"

void ft_wait_pid(t_tds* tds)
{
    if(tds == NULL)
        return;
    // waitpid(tds->pid, 0, 0);
    ft_wait_pid(tds->left_root);
    ft_wait_pid(tds->right_root);
}
