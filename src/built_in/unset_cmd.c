#include "minishell.h"



static void delete_str(t_data *data, int nb)
{
    free(data->env[nb]);
    while (data->env[nb])
    {
        data->env[nb] = data->env[nb + 1];
        nb++;
    }

}

static int is_args(char *arg, t_data *data)
{
    int i;
    int j;

    i = 0;
    if(data->is_env == true)
    {
        while(data->env[i])
        {
            j = 0;
            while(data->env[i][j] != '=')
                j++;
            if(strncmp(data->env[i], arg, j) == 0)
                return(i);
            i++;
        }
    }
    return(-1);
}

void unset_cmd(t_tds *tds, t_data *data)
{
    int i;
    int nb;

    i = 1;
    tds->code_exit = 0;
    if(data->is_env == true)
    {
        while(tds->arg[i]) //Fait tout les arguments un par un
        {
            if(ft_strncmp("PATH", tds->arg[i], 5) == 0)
            {
                data->is_env = false;
                data->is_unset = true;
                break;
            }
            nb = is_args(tds->arg[i],data);
            if(nb != -1)
                delete_str(data, nb);
            i++;
        }
    }
}

