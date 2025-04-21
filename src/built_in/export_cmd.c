#include "./minishell.h"

//Insert str dans le char** env si elle n'y est pas deja
    //FALSE = Erreur  TRUE = Success
bool insert_str(t_data *data, char *str)
{
    int i;
    char **temp;
    
    i = 0;
    while(data->env[i])
        i++;
    temp = malloc(sizeof(char *) * i+1);
    if(!temp)
        return(FALSE);
    i = 0;
    while(data->env[i])
    {
        temp[i] = ft_strdup(data->env[i]);
        if(temp[i] == NULL)
            return(FALSE);
        i++;
    }
    temp[i+1] = ft_strdup(str);
    if(temp[i+1] == NULL)
        return(FALSE);
    return(TRUE);
}

//Check si la string est ok
    //FALSE = invalid format TRUE = valid format
bool check_str(char *str, int *nb_equal)
{
    int i;

    i = 0;
    if((str[i] < 'a' || str[i] > 'z') && (str[i] < 'A' || str[i] > 'Z') && str[i] != '_')
        return(FALSE);
    i++;
    while(str[i])
    {
        if(str[i] == '=')
            (*nb_equal)++;
        //Erreur si le carac est pas une lettre, pas un chiffre, Pas un egal et pas un underscore
        if((str[i] < 'a' || str[i] > 'z') && (str[i] < 'A' || str[i] > 'Z') && str[i] != '_' && (str[i] < '0' || str[i] > '9') && str[i] != '=')
            return(FALSE);
        i++;
    }
    return(TRUE);
}

//Remplace la variable pour sa nouvelle valeur
    //FALSE = Erreur TRUE = Success
bool replace_str(t_data *data, char *str)
{   
    int i;
    int j;

    j = 0;
    i = 0;
    while(str[i]!= '=')
        i++;
    while(data->env[j])
    {
        if(!ft_strncmp(str, data->env[j], i) && data->env[j][i] == '=')
        {
            data->env[j] = ft_strdup(str);
            if(data->env[j] == NULL)
                return(NULL);
            break;
        }  
    j++;
    }
    return(TRUE);
}

//Check si la variable existe deja
    //FALSE = existe pas deja TRUE = existe deja 
bool is_already_in(char **env, char *str)
{
    int i;
    int j;

    j = 0;
    i = 0;
    while(str[i]!= '=')
        i++;
    while(env[j])
    {
        if(!ft_strncmp(str, env[j], i) && env[j][i] == '=')
            return(TRUE);
        j++;
    }
    return(FALSE);
}

//Fait l'export pour une seul string
    //FALSE = Erreur TRUE = Success
bool do_export(char *str, t_data *data)
{
    int nb_equal;
    
    nb_equal = 0;
    if(!check_str(str, &nb_equal))
    {
        printf("export: \'%s\': not a valid identifier\n", str);
        data->exit_code = 1;
        return(TRUE);
    }
    
    if(str && data->is_env == TRUE && nb_equal != 0)
    {
        if(!is_already_in(data->env, str))
        {
            if(insert_str(data, str) == FALSE)
                return(FALSE);
        }
        else
        {
            if(replace_str(data, str)== FALSE)
                return(FALSE);
        }
    }
    data->exit_code = 0;
    return(TRUE);
}

//Separe les differentes str pour les export un a la fois
    //FALSE = Erreur TRUE = Success
bool export_cmd(t_tds *tds, t_data *data)
{
    int i;
    
    i = 1;
    while(tds->arg[i])
    {
        if(do_export(tds->arg[i], data) == FALSE)
            return(FALSE);
        i++;
    }
    return(TRUE);
}

