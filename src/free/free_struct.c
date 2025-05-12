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
	int limit;

	i = 0;
	limit = token->nb_token;
	while (i < limit)
	{
		if ((token + i)->str != NULL)
			free((token + i)->str);
		if ((token + i)->files != NULL)
		{
			j = 0;
			while ((token + i)->files[j])
			{
				free((token + i)->files[j]);
				j++;
			}
			free((token + i)->files);
		}
		i++;
	}
	free(token);
}
