#include "minishell.h"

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

    if(!env)
    {
        data->env = NULL;
        data->is_env = FALSE;
        return(1);
    }
    i=0;
    data->env = malloc(sizeof(char *) * ft_size_env(env));
    if (!data->env)
        return(0);
    while(env[i])
    {
        data->env[i] = ft_strdup(env[i]);
        i++;
    }
    data->is_env = TRUE;
    return(1);
}