#include "minishell.h"


void manage_cmd(t_tds *tds, t_data *data)
{
    pid_t pid;

    pid = fork();
    if(pid == -1)
        exit(-1);
    if(!pid)
    {
        if(tds->fd_r != -1)
        {
            dup2(1, tds->fd_r);
            close(1);
        }
        if(tds->fd_w != -1)
        {
            dup2(0, tds->fd_w);
            close(0);
        }
        //check avant si le path est disponible sinon execve SEGFAULT
        execve(data->path, tds->arg, data->env);
    }
}
void manage_pipe(t_tds *tds, t_data *data)
{
    int fd[2];
    //TO DOgerer les redir juste avant 

    if(!pipe(fd) == -1)
        return(-1);
    tds->left_root->fd_w = fd[1];
    tds_exec(tds->left_root);
    tds->right_root->fd_r = fd[0];
    tds_exec(tds->right_root);
}
void manage_or(t_tds *tds, t_data *data)
{
    
}
void manage_and(t_tds *tds, t_data *data)
{
    
}
void manage_infile(t_tds *tds, t_data *data)
{
    
}
void manage_outfile(t_tds *tds, t_data *data)
{
    
}
void manage_heredoc(t_tds *tds, t_data *data)
{
    
}

//SI PAS UN OP, CHECK SI LE NODE D'AVANT EST UN REDIR ET DONC IL FAUT PAS FORK