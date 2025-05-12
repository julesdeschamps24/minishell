#include "minishell.h"
#include "tokenization.h"
#include "wildcards.h"
#include <stdio.h>
#include <stdlib.h>

void	free_tds(t_tds *head)
{
	int	i;

	if (head->right_root != NULL)
		free_tds(head->right_root);
	if (head->left_root != NULL)
		free_tds(head->left_root);
	if (head->cmd != NULL)
		free(head->cmd);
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

void	free_wildcard(t_wildcards *token)
{
	int	i;
	int	j;

	i = 0;
	while (i < token->nb_token)
	{
		if (token->str != NULL)
			free(token->str);
		if (token->files != NULL)
		{
			j = 0;
			while (token->files[j])
			{
				free(token->files[j]);
				j++;
			}
		}
		i++;
	}
	free(token);
}
