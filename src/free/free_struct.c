#include "tokenization.h"
#include "minishell.h"
#include <stdio.h>
#include <stdlib.h>

void free_tds(t_tds *head, int floor)
{
	int i;
	if(head->right_root != NULL)
		free_tds(head->right_root, floor);
	if(head->left_root != NULL)
		free_tds(head->left_root, floor);
	if(floor >= 3 && head->arg != NULL)
	{
		i = 0;
		while(head->arg[i])
		{
			free(head->arg[i]);
			i++;
		}
	}
	if(floor >= 2)
		free(head->cmd);
	if(floor >= 1)
		free(head);

}

void	free_token(t_token *token)
{
	t_token	*tmp;

	if (token != NULL)
		token = token->head;
	tmp = token;
	while (tmp != NULL)
	{
		tmp = token->next;
		if (token->content != NULL)
			free(token->content);
		free(token);
		token = tmp;
	}
}
