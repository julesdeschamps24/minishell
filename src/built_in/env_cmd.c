
#include "./minishell.h"

void env_cmd(t_tds *tds, t_data *data)
{
    if (data->is_env == FALSE)
    {
        printf("No such file or directory");
        return;
    }
    else
    print_array(data->env);
}


void print_array(char **env)
{
    int i;

    i = 0;
    while(env[i])
    {
        printf("%s", env[i]);
        i++;
    }
}

