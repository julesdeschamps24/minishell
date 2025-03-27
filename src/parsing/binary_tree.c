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
    if(node->type == REDIRECTION)
        return 1
    if(node->subtype == PIPE)
        return 2
    if(node->subtype == AND)
        return 3
    // if(node->) /*Double PIPE*/
    //     return 4
    // if(node->) /*DOUBLE AND*/
    //     return 5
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


t_tree *built_tree(t_token *head, t_token *tail)
{
    t_token *operat;
    t_token *copy;
    if(head == NULL || head == tail)
        return(NULL);
    operat = lowest_token(head, tail, 10, NULL);
    copy = duplicate_operat(operat);
    copy->root_left = built_tree(head, operat);
    copy->root_right = built_tree(operat->next, tail);
}

// void printTree(t_token *root, int level) {
//     if (!root) return;
//     printTree(root->root_right, level + 1);
//     int spaces = level;
//     while (spaces--) printf("   ");
//     printf("%s\n", root->content);
//     printTree(root->root_left, level + 1);
// }

void tree_setup(t_token *args)
{
    t_token *start;
    t_tree *tree;
    start = args;
    tree = built_tree(start, NULL);
    printTree(tree, 0);
}
