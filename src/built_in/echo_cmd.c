/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/13 15:26:45 by adrouin           #+#    #+#             */
/*   Updated: 2025/04/19 00:29:53 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./minishell.h"

void write_str(char **arg, int nb_flag)
{
    int i;

    i = nb_flag+1;
    while(arg[i])
    {
        printf("%s", arg[i]);
        if(arg[i+1])
            printf(" ");
        i++;
    }
    if(nb_flag != 0)
        printf("\n");
}


int count_flag(char **arg, int *nb_arg)
{
    int i;
    int nb_flag;

    nb_flag = 0;
    i = 1;
    while(arg[i])
    {
        if(ft_strlen(arg[i])== 2 && arg[i][0] == "-" && arg[i][1] == "n")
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
    if(nb_arg == 1) //il y a uniquement "echo"
    {
        write(1, '\n', 1);
        return;
    }
    else if(nb_arg == nb_flag +1) //echo et seulement les flags -n
        return;
    else if(nb_flag == 0) // pas de -n mais str
        write_str(tds->arg, nb_flag);
}
