#include "minishell.h"


void manage_pipe(t_tds *tds, t_data *data)
{
    int fd[2];
    //TO DOgerer les redir juste avant 

    if(pipe(fd) == -1)
        return;
    tds->left_root->fd_w = fd[1];
    tds_exec(tds->left_root, data);
    tds->right_root->fd_r = fd[0];
    tds_exec(tds->right_root, data);
    close(fd[0]);
    close(fd[1]);
}
void manage_or(t_tds *tds, t_data *data)
{
    tds_exec(tds->left_root, data);
    if(data->exit_code == 0)
        tds_exec(tds->right_root, data);
    return;
}
void manage_and(t_tds *tds, t_data *data)
{
    tds_exec(tds->left_root, data);
    if(data->exit_code != 0)
        return;
    tds_exec(tds->right_root, data);
}
void manage_infile(t_tds *tds, t_data *data)
{
    tds->left_root->fd_r = -2;
    tds->left_root->fd_rr = tds->cmd;
    if(tds->fd_w == -2)
    {
        tds->left_root->fd_w = tds->fd_w;
        tds->left_root->fd_ww = tds->fd_ww;
    }
    tds_exec(tds->left_root, data);       
}
void manage_outfile(t_tds *tds, t_data *data)
{
    tds->left_root->fd_w = -2;
    tds->left_root->fd_ww = tds->cmd;
    if(tds->fd_r == -2)
    {
        tds->left_root->fd_r = tds->fd_r;
        tds->left_root->fd_rr = tds->fd_rr;
    }
    tds_exec(tds->left_root, data);       
}


//SI PAS UN OP, CHECK SI LE NODE D'AVANT EST UN REDIR ET DONC IL FAUT PAS FORK