#include "error.h"
#include "minishell.h"
#include <stdlib.h>



//Initialise le ptr sur le path
void init_path(t_data *data)
{
    int i;

    i = 0;
    while(data->env[i])
    {
        if (strncmp(data->env[i], "PATH=", 5) == 0)
        {
            data->path = data->env[i];
            return;
        }
        i++;
    }
}

//Prend la taille du char **env
static int ft_size_env(char **env)
{
    int i;

    i = 0;
    while(env[i])
        i++;
    return(i);
}

//Initialise les variables env et le bool
int init_env(t_data *data, char **env)
{
    int i;

    i = 0;
    while(env[i])
        i++;
    if(i == 0)
    {
        data->env = NULL;
        data->is_env = false;
        return(1);
    }
    i=0;
    data->env = malloc(sizeof(char *) * (ft_size_env(env) + 1));
    if (!data->env)
		return (err_msg(MEM_ALLOC_MSG, data, 1, 1));
    while(env[i])
    {
        data->env[i] = ft_strdup(env[i]);
		if(!data->env[i])
			return (err_msg(MEM_ALLOC_MSG, data, 1, 2));
        i++;
    }
	data->env[i] = NULL;
    init_path(data);
    data->safe_env = data->env;
    data->is_env = true;
    return(0);
}
