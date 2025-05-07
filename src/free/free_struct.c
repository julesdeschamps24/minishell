#include "minishell.h"
#include "tokenization.h"
#include <stdio.h>
#include <stdlib.h>

void	free_tds(t_tds *head)
{
	int	i;

	if (head->right_root != NULL)
		free_tds(head->right_root);
	if (head->left_root != NULL)
		free_tds(head->left_root);
	if (head->fd_rr != NULL)
		free(head->fd_rr);
	if (head->fd_ww != NULL)
		free(head->fd_ww);
	if (head->arg != NULL)
	{
		i = 0;
		while (head->arg[i])
		{
			free(head->arg[i]);
			i++;
		}
		free(head->arg);
	}
	if (head->cmd != NULL)
		free(head->cmd);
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
