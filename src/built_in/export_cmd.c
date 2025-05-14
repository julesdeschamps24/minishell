#include "./minishell.h"

bool insert_str(t_data *data, char *str)
{
    int i;
    char **temp;
    
    i = 0;
    while(data->env[i])
        i++;
    temp = malloc(sizeof(char *) * i+1);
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
    temp[i+1] = NULL;
    data->env = temp;
    return(true);
}

bool check_str(char *str, int *nb_equal)
{
    int i;

    i = 0;
    if((str[i] < 'a' || str[i] > 'z') && (str[i] < 'A' || str[i] > 'Z') && str[i] != '_')
        return(false);
    i++;
    while(str[i])
    {
        if(str[i] == '=')
            (*nb_equal)++;
        if((str[i] < 'a' || str[i] > 'z') && (str[i] < 'A' || str[i] > 'Z') && str[i] != '_' && (str[i] < '0' || str[i] > '9') && str[i] != '=' && str[i] != ':' && str[i] != '+')
        {
            if(str[i] == '+' && str[i+1] == '=')
                continue;
            return(false);
        }
        i++;
    }
    return(true);
}


bool replace_str(t_data *data, char *str)
{   
    int i;
    int j;
    int count_p;
    int arg_len;
    char *temp;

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
        if(count_p != 0)
        {
            if (ft_strncmp(str, data->env[j], i-1) == 0)
            {
                arg_len = ft_strlen(str+i+1) + ft_strlen(data->env[j]) + 1;
                temp = malloc(sizeof(char) * arg_len);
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
                return(NULL);
            break;
        }  
    j++;
    }
    return(true);
}

bool is_already_in(char **env, char *str)
{
    int i;
    int j;
    int count_p;

    j = 0;
    i = 0;
    count_p = 0;
    while(str[i]!= '=')
    {
        if(str[i] == '+')
            count_p++;
        i++;
    }
    if(count_p != 0)
    {
        while(env[j])
        {
            if(ft_strncmp(str, env[j], i-1) == 0)
                return(true);
            j++;
        }
    }
    else
    {
        while(env[j])
        {
            if(ft_strncmp(str, env[j], i) == 0 && env[j][i] == '=')
                return(true);
            j++;
        }
    }
    return(false);
}

bool do_export(char *str, t_data *data)
{
    int nb_equal;
    
    nb_equal = 0;
    if(!check_str(str, &nb_equal))
    {
        ft_printf_err("export: \'%s\': not a valid identifier\n", str);
        data->exit_code = 1;
        return(true);
    }
    
    if(str && data->is_env == true && nb_equal != 0)
    {
        if(!is_already_in(data->env, str))
        {
            if(insert_str(data, str) == false)
                return(false);
        }
        else
        {
            if(replace_str(data, str)== false)
                return(false);
        }
    }
    data->exit_code = 0;
    return(true);
}

bool export_cmd(t_tds *tds, t_data *data)
{
    int i;
    
    i = 1;
    while(tds->arg[i])
    {
        // printf("strlen %d\n", ft_strlen(tds->arg[i]));
        // printf("strncmp = %d\n", ft_strncmp(data->path, tds->arg[i], ft_strlen(tds->arg[i])));
        if(data->is_env == false && ft_strncmp(data->path, tds->arg[i], ft_strlen(tds->arg[i])) == 0)
        {
            data->env = data->safe_env;
            data->is_env = true;
            i++;
            continue;
        }
        if(do_export(tds->arg[i], data) == false)
            return(false);
        i++;
    }
    return(true);
}
