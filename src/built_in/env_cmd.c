
#include "./minishell.h"

//Check si env est dispo et fait print ou non
void env_cmd(t_tds *tds, t_data *data)
{
    if (data->is_env == FALSE)
        printf("No such file or directory");
    else
        print_array(data->env);
}

//Print char **env
static void print_array(char **env)
{
    int i;

    i = 0;
    while(env[i])
    {
        printf("%s", env[i]);
        i++;
    }
}

