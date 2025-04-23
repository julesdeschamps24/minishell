#include "tokenization.h"
#include "minishell.h"
#include <stdio.h>
#include <stdlib.h>

void	free_tok(t_token *tok)
{
	t_token	*tmp;

	if (tok != NULL)
		tok = tok->head;
	tmp = tok;
	while (tmp != NULL)
	{
		tmp = tok->next;
		if (tok->content != NULL)
			free(tok->content);
		free(tok);
		tok = tmp;
	}
}
