#include "minishell.h"
#include "tokenization.h"
#include <stdio.h>

// int	ft_lstsize(t_token *lst)
// {
	// int	size;
// 
	// size = 0;
	// while (lst)
	// {
		// size++;
		// lst = lst->next;
	// }
	// return (size);
// }
// 
// int	get_type(t_token *node)
// {
	// if (!node)
		// return (10);
	// if (node->type == REDIRECTION) /** >> <<*/
		// return (1);
	// if (node->subtype == ELSE) /** | */
		// return (2);
	// if (node->subtype == AND) /** && */
		// return (3);
	// if (node->subtype == PIPE) /** || ? */
		// return (4);
	// return (10);
// }
// 
// t_token	*lowest_token(t_token *node, t_token *tail, int min, t_token *lowest)
// {
	// int	current_priority;
// 
	// if (node == tail)
		// return (lowest);
	// current_priority = get_type(node);
	// if (current_priority <= min)
	// {
		// lowest = node;
		// min = current_priority;
	// }
	// return (lowest_token(node->next, tail, min, lowest));
// }
// 
// t_token	*duplicate_operat(t_token *oper)
// {
	// t_token	*node;
// 
	// node = malloc(sizeof(t_token));
	// if (!oper)
		// return (NULL);
	// node->content = oper->content;
	// node->root_left = NULL;
	// node->root_right = NULL;
	// return (node);
// }
// 
// t_token	*built_tree(t_token *head, t_token *tail)
// {
	// t_token	*operat;
	// t_token	*copy;
// 
	// if (head == NULL || head == tail)
		// return (NULL);
	// operat = lowest_token(head, tail, 10, NULL);
	// copy = duplicate_operat(operat);
	// copy->root_left = built_tree(head, operat);
	// copy->root_right = built_tree(operat->next, tail);
	// return (copy);
// }
// 
// t_cat	give_cat(t_token *node)
// {
	// if (!node)
		// return (IS_CMD);
	// if (node->type == REDIRECTION) /** >> <<*/
		// return (1);
	// if (node->subtype == ELSE) /** | */
		// return (IS_PIPE);
	// if (node->subtype == AND) /** && */
		// return (IS_AND);
	// if (node->subtype == PIPE) /** || ? */
		// return (IS_PIPE);
	// return (IS_CMD);
// }
// 
// t_tds	*duplicate_tree(t_token *tree)
// {
	// t_tds	*node;
// 
	// if (!tree)
		// return (0);
	// node = malloc(sizeof(t_tds));
	// if (!node)
		// return (0);
	// node->cmd = ft_strdup(tree->content);
	// node->cat = give_cat(tree);
	// node->left_root = duplicate_tree(tree->root_left);
	// node->right_root = duplicate_tree(tree->root_right);
	// return (node);
// }
// 
// void	free_tree(t_token *tree)
// {
	// if (!tree)
		// return ;
	// free(tree->content);
	// free_tree(tree->root_left);
	// free_tree(tree->root_right);
	// free(tree);
// }
// 

static void priority(t_token *args)
{
	if(args->type == OPERATOR)
	{
		if(args->subtype == ELSE)
			args->priority = 0;
		if(args->subtype == AND)
			args->priority = 1;
		if(args->subtype == PIPE)
			args->priority = 2;
	}
	else if(args->type == REDIRECTION)
		args->priority = 3;
	else
		args->priority = 4;
	printf("%d | ", args->priority);
}

static t_tds *init_tree(t_token *args)
{
	t_tds *tree;

	tree = NULL;
	// while(args != NULL)
}

void	tree_setup(t_token *args, t_data *data)
{
	t_token	*tree;
	t_tds *tds;

	while(args != NULL)
	{
		priority(args);
		args = args->next;
	}
	init_tree(args->head);
	// tree = built_tree(start, NULL);
	// data->tds = duplicate_tree(tree);
	// free_tree(tree);
}
