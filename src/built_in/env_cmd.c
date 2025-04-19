/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_cmd.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/13 17:50:21 by adrouin           #+#    #+#             */
/*   Updated: 2025/03/17 18:29:48 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./minishell.h"

void env_cmd(t_tds *tds, t_data *data)
{
    if (data->is_env_ == FALSE)
    {
        printf("No such file or directory");
        return;
    }
    else
    print_array(data->env);
}


void print_array(char **env)
{
    int i;

    i = 0;
    while(env[i])
    {
        printf("%s", env[i]);
        i++;
    }
}

