
#include "./minishell.h"

//Print char **env
static void print_array(char **env)
{
    int i;

    i = 0;
    while(env[i])
    {
        printf("%s\n", env[i]);
        i++;
    }
}
//Check si env est dispo et fait print ou non
void env_cmd(t_data *data)
{
    if (data->is_env == FALSE)
        printf("No such file or directory\n");
    else
        print_array(data->env);
}


