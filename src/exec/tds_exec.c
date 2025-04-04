/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tds_exec.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/01 17:56:10 by Code              #+#    #+#             */
/*   Updated: 2025/04/04 20:37:20 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void treeprint(t_tds *root, int level)
{
        if (root == NULL)
                return;
        for (int i = 0; i < level; i++)
                printf(i == level - 1 ? "|-" : "  ");
        printf("%s-%d\n", root->content, level);
        
        treeprint(root->left_root, level + 1);
        treeprint(root->right_root, level + 1);
}

void parse_node(t_tds *tds)
{
        if(tds->category == IS_AND)
                manage_and(tds);
        else if(tds->category == IS_OR)
                manage_or(tds);
        else if(tds->category == IS_PIPE)
                manage_pipe(tds);
        else if(tds->category == IS_REDIR)
                manage_redir(tds);
}


int tds_exec(t_tds *tds) 
{
        treeprint(tds, 0);
        parse_node(tds);
        if(tds->category == IS_CMD)
        {
                
        }
} 