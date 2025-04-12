/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_cmd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/14 19:18:09 by adrouin           #+#    #+#             */
/*   Updated: 2025/03/19 17:01:55 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./minishell.h"

bool check_str(char *str, int *nb_equal)
{
    int i;

    i = 0;
    if((str[i] < 'a' || str[i] > 'z') && (str[i] < 'A' || str[i] > 'Z') && str[i] != '_')
        return(0);
    i++;
    while(str[i])
    {
        if(str[i] == '=')
            (*nb_equal)++;
        //Erreur si le carac est pas une lettre, pas un chiffre, Pas un egal et pas un underscore
        if((str[i] < 'a' || str[i] > 'z') && (str[i] < 'A' || str[i] > 'Z') && str[i] != '_' && (str[i] < '0' || str[i] > '9') && str[i] != '=')
            return(0);
        i++;
    }
    return(1);
}

void replace_str(t_list *env, char *str, t_data *data)
{
    t_list *temp;
    
    size_t i;

    i = 0;
    temp = env;
    while(str[i]!= '=')
        i++;
    while(env)
    {
        // printf("env->str : %s\n", env->str);
        if(!ft_strncmp(str, env->str, i) && env->str[i] == '=')
        {
            env->str = ft_strdup(str);
            if(env->str == NULL)
                exit_msg("Error during malloc allocation\n", data, 0, 0);
            break;
        }
        env = env->next;
    }
    env = temp;
}


bool is_in_list(t_list *env, char *str)
{
    t_list *temp;
    size_t i;

    i = 0;
    temp = env;
    while(str[i]!= '=')
        i++;
    while(temp)
    {
        if(!ft_strncmp(str, temp->str, i) && temp->str[i] == '=')
            return(TRUE);
        temp = temp->next;
    }
    return(FALSE);
}

void export_cmd(t_data *data, char *str)
{
    t_list *new;
    int nb_equal;
    
    nb_equal = 0;
    if(!check_str(str, &nb_equal))
    {
        printf("export: \'%s\': not a valid identifier\n", str);
        data->exit_code = 1;
        return;
    }
    
    if(str && data->is_env_set == TRUE && nb_equal != 0)
    {
        if(!is_in_list(data->env, str))
        {
            new = ft_lstnew(str);
            ft_lstaddback(&data->env, new);
        }
        else
            replace_str(data->env, str, data);
    }
    data->exit_code = 0;
    return;
}

void pre_export_cmd(t_data *data, char *str)
{
    char **args;
    int i;

    i = 0;
    args = ft_split(str, ' ');
    while(args[i])
    {
        export_cmd(data, args[i]);
        i++;
    }
    i = 0;
    while(args[i])
    {
        free(args[i]);
        i++;
    }
    free(args);
}