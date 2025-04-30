#include "minishell.h"

static void treeprint(t_tds *root, int level)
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
        printf("Command : %s\n", root->cmd);
        printf("Fd_r = %d\n", root->fd_r);
        printf("Fd_w = %d\n", root->fd_w);
        printf("pid process : %d\n", root->pid);
        printf("-----------------------------------------------\n");
        treeprint(root->left_root, level + 1);
        treeprint(root->right_root, level + 1);
}



void debug(t_tds* tds, t_data *data)
{
        treeprint(tds, 0);
}