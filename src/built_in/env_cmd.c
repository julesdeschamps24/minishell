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

void env_cmd(t_list *env, bool is_env_unset)
{
    if (is_env_unset == FALSE)
    {
        printf("No such file or directory");
        return;
    }
    else
    print_list(env);
}
void print_list(t_list *env) {
    t_list *current = env;
    while (current != NULL) {
        printf("%s\n", current->str);
        current = current->next;
	}
}

