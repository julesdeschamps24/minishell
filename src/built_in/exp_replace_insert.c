#include "minishell.h"

bool replace_str(t_data *data, char *str)
{   
    int i;
    int j;
    int count_p;
    int res;

    count_p = 0;
    j = 0;
    i = 0;
    while(str[i]!= '=')
    {
        if(str[i] == '+')
            count_p++;
        i++;
    }
    while(data->env[j])
    {
        res = do_replace(data, str, j, i, count_p);
        if(res == false)
            return(false);
        if(res == true)
            break;
        j++;
    }
    return(true);
}
int do_replace(t_data *data, char *str, int j, int i, int count_p)
{
    char *temp;

    if(count_p != 0)
    {
        if (ft_strncmp(str, data->env[j], i-1) == 0)
        {
            temp = malloc(sizeof(char) * (ft_strlen(str+i+1) + ft_strlen(data->env[j]) + 1));
            if (temp == NULL) 
                return false;  
            ft_strlcpy(temp, data->env[j], ft_strlen(data->env[j])+1);
            ft_strcat(temp, str + i + 1);
            free(data->env[j]);
            data->env[j] = temp; 
            return true;
        }
    }
    else if(!ft_strncmp(str, data->env[j], i) && data->env[j][i] == '=')
    {
        data->env[j] = ft_strdup(str);
        if(data->env[j] == NULL)
            return(false);
        return(true);
    }
    return(-1);
}

bool insert_str(t_data *data, char *str)
{
    int i;
    char **temp;
    
    i = 0;
    while(data->env[i])
        i++;
    temp = ft_calloc(sizeof(char *),i+2);
    if(!temp)
        return(false);
    i = 0;
    while(data->env[i])
    {
        temp[i] = ft_strdup(data->env[i]);
        if(temp[i] == NULL)
            return(false);
        i++;
    }
    temp[i] = ft_strdup(str);
    if(temp[i] == NULL)
        return(false);
    data->env = temp;
    return(true);
}
