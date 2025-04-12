#include "minishell.h"


//Null si erreur malloc || -1 si pas de chemin || char *path si chemin valide
static char *check_data_path(char *cmd, t_data *data, int *no_path)
{
    char **part_path;
    char *path;
    int i;

    i = 0;
    part_path = ft_split(data->path+5, ':');
    if(!part_path)
    {
        
    }
        return(NULL);
    cmd = ft_strjoin(cmd, (const char *)'/');
    if(!cmd)
        return(NULL);
    while(part_path[i])
    {
        path = ft_strjoin(part_path[i], cmd);
        if(!path)
            return(NULL);
        if(access(path, X_OK))
        {
            // free_array(part_path);
            return(path);
        }
        free(path);
        i++;
    }
    (*no_path) = 1;
    return(NULL);
}


static char *check_path(char *cmd, t_data *data)
{
    int i;
    char *path;
    int no_path;
    char pwd[PATH_MAX];

    i = 0;
    no_path = 0;
    if(ft_strchr(cmd, (int)'/') != NULL) //CHECK SI LE CHEMIN EST AVEC LA COMMANDE 
        return(cmd);
    if(data->path != NULL) //CHECK AVEC LE PATH_ENV
    {
        path = check_data_path(cmd, data, &no_path);
        if(!path && no_path != 1)
            return(NULL);
        if(no_path == 0)
            return(path);
    }
    if(!getcwd(pwd, PATH_MAX)) //CHECK DANS LE REPERTOIRE COMMUN
        return(NULL); 
    cmd = ft_strjoin(cmd, (const char *)'/');
    if(!cmd)
        return(NULL);
    path = ft_strjoin(pwd, cmd);
    if(!path)
        return(NULL);
    return(path);
}

static int do_access(char *path, char *cmd)
{
    if(!path)
    {
        printf("%s: No such file or directory", cmd);
        return(0);
    }
    if(access(path, X_OK))
        return(1);
    return(0);
        //OPEN SPECIAL POUR HEREDOC ET APPEND
}


void manage_cmd(t_tds *tds, t_data *data)
{
    pid_t pid;
    char *path;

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
        //TODO Check si path est a null et protect sinon SEGFAULT
        if(do_access(path, tds->cmd)== 1)
            execve(data->path, tds->arg, data->env);
    }
}