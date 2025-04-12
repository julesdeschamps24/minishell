/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/13 15:26:45 by adrouin           #+#    #+#             */
/*   Updated: 2025/03/17 18:29:55 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./minishell.h"

bool is_flag_str(char *str)
{
    int i;

    i = 0;
    if(str[i] && str[i] == '-')
    {
        i++;
        if(str[i] && (str[i] == 'n' || str[i] == 'e' || str[i] == 'E'))
            return(0);
    }
    return(1);
}

void echo_cmd(char *str, bool flag)
{
    int i;

    i = 0;
    if(!str && flag == 1)
        write(1, "\n", 1);
    else if(!str && flag == 0)
        return;
    else
    {
        if(flag == 1 && !is_flag_str(str))
            return;
        while(str[i])
        {
            write(1, &str[i], 1);
            i++;                
        }
        if(flag == 0)
        write(1, "\n", 1);
    }
}
