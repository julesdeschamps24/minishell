#include "tokenization.h"
#include "minishell.h"
#include <stdio.h>
#include <stdlib.h>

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
