#include "minishell.h"


void manage_here_doc(t_tds *tds, t_data *data)
{
    int i;
    char *str;

    i = 1;
    while(1)
    {
        tds->fd_rr = ft_itoa(getpid() + i);
        tds->fd_r = open(tds->fd_rr, O_WRONLY | O_CREAT | O_EXCL, 0777);
        if (tds->fd_r != -1 && tds->fd_r != EEXIST)
        {
            while(1)
            {
                
                str = readline("> ");
                if(ft_strncmp(str, tds->cmd, ft_strlen(str)) == 0)
                    break;
            }
            if(!tds->left_root)
            {
                unlink(tds->fd_rr);
                free(tds->fd_rr);
                return;        
            }
            tds->left_root->is_here_doc = true;
            tds->left_root->fd_r = tds->fd_r;
            tds->left_root->fd_rr = tds->fd_rr;
            break;
        }
        free(tds->fd_rr);
        i++;
    }
    tds_exec(tds->left_root, data);
}
