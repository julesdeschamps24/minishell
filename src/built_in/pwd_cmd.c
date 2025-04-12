/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd_cmd.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/13 17:11:11 by adrouin           #+#    #+#             */
/*   Updated: 2025/03/17 18:30:06 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./minishell.h"

void pwd_cmd(void)
{
    char path[PATH_MAX];
    
    if(!getcwd(path, PATH_MAX))
        return;
    ft_printf("%s\n", path);
}
