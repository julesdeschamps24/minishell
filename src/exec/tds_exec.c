/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tds_exec.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/01 17:56:10 by Code              #+#    #+#             */
/*   Updated: 2025/04/09 19:21:20 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void treeprint(t_tds *root, int level)
{
        static char *greg[7]= {
                "IS_CMD",
	"|",
	"||",
	"&&",
	"<<",
	"<",
	">" 
        };
        if (root == NULL)
                return;
        for (int i = 0; i < level; i++)
                printf(i == level - 1 ? "|-" : "  ");
        printf("type = %s\n", greg[root->cat]);
        treeprint(root->left_root, level + 1);
        treeprint(root->right_root, level + 1);
}


int tds_exec(t_tds *tds, t_data *data) 
{
        static manager_func managers[7]= {
                manage_cmd,
                manage_pipe,
                manage_or,
                manage_and,
                manage_heredoc,
                manage_infile,
                manage_outfile
        };
        treeprint(tds, 0);
        managers[tds->cat](tds, data);
        return(0);
} 