#include "minishell.h"

static char *check_data_path(char *cmd, t_data *data)
{
    char **part_path;
    char *path;
    int i;

    i = 0;
    part_path = ft_split(data->path+5, ":");
    if(!part_path)
        return(NULL); //EXIT_EXEC
    cmd = ft_strjoin(cmd, "/");
    if(!cmd)
        return(NULL); //EXIT_EXEC
    while(part_path[i])
    {
        path = ft_strjoin(part_path[i], cmd);
        if(!path)
            return(NULL); //EXIT_EXEC
        if(access(path, X_OK))
        {
            free_array(part_path);
            return(path);
        }
        free(path);
        i++;
    }
    return(NULL);
}


static char *check_path(char *cmd, t_data *data)
{
    int i;
    char *path;
    char *pwd[PATH_MAX];

    i = 0;
    if(ft_strchr(cmd, '/') != NULL)
        return(cmd);
    if(data->path != NULL) //CHECK AVEC LE PATH_ENV
    {
        path = check_data_path(cmd, data);
        if(!path)
            return(NULL); //EXIT_EXEC
        return(path);
    }
    if(!getcwd(pwd, PATH_MAX))
        return(NULL); //EXIT_EXEC
    cmd = ft_strjoin(cmd, '/');
    if(!cmd)
        return(NULL); //EXIT_EXEC
    path = ft_strjoin(pwd, cmd);
    if(!path)
        return(NULL); //EXIT_EXEC
    return(path);
}


void manage_cmd(t_tds *tds, t_data *data)
{
    pid_t pid;
    char path;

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

        path = check_path(tds->cmd, data);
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