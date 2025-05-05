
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
void env_cmd(t_tds *tds, t_data *data)
{
    if (data->is_env == false)
    {
        printf("No such file or directory\n");
        tds->code_exit = 127;
    }
    else
    {
        print_array(data->env);
        tds->code_exit = 0;
    }
}


