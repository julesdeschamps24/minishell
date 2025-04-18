#include "minishell.h"


void print_char_array(char **array) {
    if (!array) {
        printf("(null)\n");
        return;
    }

    int i = 0;
    while (array[i]) {
        printf("[%d]: %s\n", i, array[i]);
        i++;
    }
}

static char *check_data_path(char *cmd, t_data *data, int *no_path)
{
    char **part_path;
    char *path;
    int i;

    i = 0;
    part_path = ft_split(data->path+5, ':');
    if(!part_path)
    {
        (*no_path) = -1;
        return(NULL);
    }
    cmd = ft_strjoin("/", cmd);
    if(!cmd)
    {
        (*no_path) = -1;
        return(NULL);
    }
    while(part_path[i])
    {
        path = ft_strjoin(part_path[i], cmd);
        if(!path)
        {
            (*no_path) = -1;
            return(NULL);
        }
        if(access(path, X_OK) == 0)
        {
            // free_array(part_path);
            (*no_path) = 0;
            return(path);
        }
        free(path);
        i++;
    }
    (*no_path) = 1;
    return(NULL);
}
//no_path = 1 ->Chemin trouvé et pas de probleme
//no_path = 0 -> Pas trouvé le chemin mais pas de probleme
//no_path = -1 probleme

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
        if(no_path == -1)
            return(NULL);
        if(!path && no_path == 1)
            return(NULL);
        if(no_path == 0)
            return(path);
    }
    if(!getcwd(pwd, PATH_MAX)) //CHECK DANS LE REPERTOIRE COMMUN
        return(NULL); 
    cmd = ft_strjoin(cmd, "/");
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
    if(access(path, X_OK) == 0)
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
    if(pid == 0)
    {
        if(tds->fd_r != -2)
        {
            dup2(1, tds->fd_r);
            close(1);
        }
        if(tds->fd_w != -2)
        {
            dup2(0, tds->fd_w);
            close(0);
        }
        path = check_path(tds->cmd, data);
        //TODO Check si path est a null et protect sinon SEGFAULT
        if(do_access(path, tds->cmd) == 1)    
            execve(path, tds->arg, data->env);
    }
}