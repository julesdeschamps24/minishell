/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset_cmd.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/15 12:23:57 by adrouin           #+#    #+#             */
/*   Updated: 2025/03/15 12:45:02 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void unset_cmd(t_data *data)
{
    if(data->is_env_set == FALSE)
        return;
    else
        data->is_env_set = FALSE;
}