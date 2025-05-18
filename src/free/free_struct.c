#include "minishell.h"
#include "tokenization.h"
#include "wildcards.h"
#include "libft.h"
#include <stdio.h>
#include <stdlib.h>

void free_hd_data(t_heredoc_data *hd)
{
	t_heredoc_data *it;

	while(hd != NULL)
	{
		it = hd;
		hd = hd->next;
		if(it->input != NULL)
			free(it->input);
		free(it);
	}
}

void	free_tds(t_tds *head)
{
	if (head->right_root != NULL)
		free_tds(head->right_root);
	if (head->left_root != NULL)
		free_tds(head->left_root);
	if (head->cmd != NULL)
		free(head->cmd);
	if (head->arg != NULL)
		free_s_array(head->arg);
	if(head->hd_data != NULL)
		free_hd_data(head->hd_data);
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
