#include "error.h"
#include "minishell.h"
#include "tokenization.h"
#include <stdlib.h>

t_token	*last_token(t_token *tok)
{
	t_token	*it;

	it = tok;
	while (it->next != NULL)
		it = it->next;
	return (it);
}

t_token	*first_token(t_token *tok)
{
	t_token	*it;

	it = tok;
	while (it->prev != NULL)
		it = it->prev;
	return (it);
}


static t_token	*new_token(char *content, t_tok_data data, t_token *head)
{
	t_token	*new;

	new = malloc(sizeof(t_token) * 1);
	if (!new)
		return (NULL);
	new->content = content;
	new->state = data.state;
	new->type = data.type;
	new->close = data.close;
	new->subtype = SB_NULL;
	new->infiles = NULL;
	new->outfiles = NULL;
	new->heredoc = NULL;
	new->next = NULL;
	new->prev = NULL;
	if(head == NULL)
		new->head = new;
	else
		new->head = head;
	return (new);
}

void	append_token(char *content, t_token **tok, t_tok_data data)
{
	t_token	*new;
	t_token	*it;

	if (*tok == NULL)
	{
		*tok = new_token(content, data, NULL);
		if (!(*tok))
		{
			free(content);
			exit_msg(MEM_ALLOC_MSG, NULL, 0, 0);
		}
	}
	else
	{
		it = last_token(*tok);
		new = new_token(content, data, (*tok)->head);
		if (!new)
		{
			free(content);
			exit_msg(MEM_ALLOC_MSG, (&(**tok)), 1, 1);
		}
		it->next = new;
		new->prev = it;
	}
}
