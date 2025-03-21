#include "tokenization.h"
#include <stdio.h>
#include <stdlib.h>

void	free_tok(t_token *tok)
{
	t_token	*tmp;

	tmp = tok;
	while (tmp != NULL)
	{
		tmp = tok->prev;
		free(tok->content);
		free(tok);
		tok = tmp;
	}
}
