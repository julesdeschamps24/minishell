/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/13 15:26:45 by adrouin           #+#    #+#             */
/*   Updated: 2025/04/18 23:28:29 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./minishell.h"

bool is_n_flag(char **arg, int nb_flag)
{
    int i;

    i = 1;
    while(arg[i])
    {
        if(ft_strlen(arg[i]) == 2 && ft_strncmp(arg[i], "-n", 2) == 0);
            return(TRUE);
        i++;
    }
    return(FALSE);
}

int count_flag(char **arg, int *nb_arg)
{
    int i;
    int nb_flag;

    nb_flag = 0;
    i = 1;
    while(arg[i])
    {
        if(ft_strlen(arg[i])== 2 && arg[i][0] == "-" && ft_strchr("neE", arg[i][1]) != NULL)
            nb_flag += 1;
        i++;
    }
    (*nb_arg) = i;
    return(nb_flag);
}

void echo_cmd(t_tds *tds)
{
    int nb_flag;
    int nb_arg;
    
    nb_flag = count_flag(tds->arg, nb_arg);
    if(nb_arg == 1 && nb_flag == 0)
    {
        write(1, '\n', 1);
        return;
    }
    else if(nb_arg == nb_flag +1)
    {
        if(is_n_flag(tds->arg, nb_flag) == TRUE)
            return;
        write(1, '\n', 1);
        return;
    }
    else if(nb_flag == 0)
    {
        //gerer uniquement si il y a des flags
    }
    write_str(tds->arg);
    
}
