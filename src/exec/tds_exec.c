/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tds_exec.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/01 17:56:10 by Code              #+#    #+#             */
/*   Updated: 2025/04/26 05:46:40 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int tds_exec(t_tds *tds, t_data *data) 
{
        const manager_func managers[6]= {
                manage_cmd,
                manage_pipe,
                manage_or,
                manage_and,
                manage_infile,
                manage_outfile
        };
        managers[tds->cat](tds, data);
        return(0);
} 