#include "minishell.h"

int	ft_lstsize(t_token *lst)
{
	int	size;

	size = 0;
	while (lst)
	{
		size++;
		lst = lst->next;
	}
	return (size);
}

int get_type(t_token *node)
{
    if(!node)
        return (10);
    if(node->type == REDIRECTION) /** >> <<*/
        return (1);
    if(node->subtype == PIPE) /** | */
        return (2);
    if(node->type == AND) /** && */
        return (3);
    if(node->type == ELSE) /** || ? */ 
        return (4);
    return (10);
}


t_token *lowest_token(t_token *node, t_token *tail, int min, t_token *lowest)
{
    int current_priority;

    if(node == tail)
        return(lowest);
    current_priority = get_type(node);
    if(current_priority <= min)
    {
        lowest = node;
        min = current_priority;
    }
    return(lowest_token(node->next, tail, min, lowest));
}

t_token *duplicate_operat(t_token *oper)
{
    t_token *node;
    node = malloc(sizeof(t_token));
    if(!oper)
        return NULL;
    node->content = oper->content;
    node->root_left = NULL;
    node->root_right = NULL;
    return node;
}


t_token *built_tree(t_token *head, t_token *tail)
{
    t_token *operat;
    t_token *copy;
    if(head == NULL || head == tail)
        return(NULL);
    operat = lowest_token(head, tail, 10, NULL);
    copy = duplicate_operat(operat);
    copy->root_left = built_tree(head, operat);
    copy->root_right = built_tree(operat->next, tail);
    return(copy);
}

// // Fonction pour trouver la hauteur de l'arbre
// int treeHeight(t_token* root) {
//     if (root == NULL) return 0;
//     int leftHeight = treeHeight(root->root_left);
//     int rightHeight = treeHeight(root->root_right);
//     return (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
// }

// // Fonction pour afficher un niveau spécifique de l'arbre
// void printLevel(t_token* root, int level, int space) {
//     if (root == NULL) {
//         for (int i = 0; i < space; i++) printf("   ");
//         printf("   ");
//         return;
//     }
//     if (level == 1) {
//         // Print the content of the node
//         for (int i = 0; i < space; i++) printf("   ");
//         printf("%s ", root->content);
//     } else if (level > 1) {
//         // Recursively print left and right children with adjusted spaces
//         printLevel(root->root_left, level - 1, space / 2);
//         printLevel(root->root_right, level - 1, space / 2);
//     }
// }

// // Fonction pour afficher l'arbre de manière structurée
// void printTree(t_token* root) {
//     int h = treeHeight(root);
//     int space = 8; // Espacement initial pour l'affichage (plus petit pour éviter trop de décalage)

//     for (int i = 1; i <= h; i++) {
//         printLevel(root, i, space);
//         printf("\n");
//         space /= 2; // Réduit l'espace pour le niveau suivant
//     }
// }

void tree_setup(t_token *args, t_data *data)
{
    t_token *start;
    start = args;
    data->dsa = built_tree(start, NULL);
    // printTree(tree);
}
