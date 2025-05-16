#include "minishell.h"


void manage_here_doc(t_tds *tds, t_data *data)
{
    int i;
    char *str;

    i = 1;
    while(1)
    {
        tds->infile = ft_itoa(getpid() + i);
        tds->fd_r = open(tds->infile, O_WRONLY | O_CREAT | O_EXCL, 0777);
        if (tds->fd_r != -1 && tds->fd_r != EEXIST)
        {
            while(1)
            {
                
                str = readline("> ");
                if(ft_strncmp(str, tds->cmd, ft_strlen(str)) == 0)
                    break;
                write(tds->fd_r, str, ft_strlen(str));
                write(tds->fd_r, "\n", 1);
            }
            if(!tds->left_root)
            {
                unlink(tds->infile);
                free(tds->infile);
                return;        
            }
            tds->left_root->is_here_doc = true;
            tds->left_root->fd_r = tds->fd_r;
            tds->left_root->infile = tds->infile;
            break;
        }
        free(tds->infile);
        i++;
    }
    tds_exec(tds->left_root, data);
}
