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

void end_data(t_data *data)
{
	int i;

	i = 0;
	while(data->env[i] != NULL)
	{
		free(data->env[i]);
		i++;
	}
	free(data->env);
	free(data);
}
