#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int	redirection_counter(t_token *start)
{
	int	occ;

	occ = 0;
	while (start != NULL)
	{
		occ++;
		if (start->priority < 3)
			break ;
		start = start->prev;
	}
	return (occ / 2);
}

bool	cmd_in(t_token *start)
{
	bool	is_cmd;

	is_cmd = false;
	while (start != NULL && (start->priority == 4 || start->priority == 3))
	{
		if (start->priority == 4)
			is_cmd = true;
		start = start->prev;
	}
	return (is_cmd);
}

t_token	*add_operator(t_tds *new, t_token *args, t_cat op)
{
	new->cat = op;
	new->arg = NULL;
	new->cmd = NULL;
	return (update_token(args, 1));
}

t_token	*assign_redirection(t_tds *new, t_token *args, t_subtype sub)
{
	new->cmd = ft_strdup(args->content);
	if (new->cmd == NULL)
		return (NULL);
	if (sub == HEREDOC)
		new->cat = IS_HEREDOC;
	else if (sub == R_IN)
	{
		new->cat = IS_INFILE;
		new->infile = new->cmd;
	}
	else if (sub == R_OUT)
	{
		new->cat = IS_OUTFILE;
		new->outfile = new->cmd;
	}
	else
	{
		new->cat = IS_APPEND;
		new->outfile = new->cmd;
	}
	return (update_token(args, 2));
}

t_token	*update_token(t_token *args, int i)
{
	int	j;

	j = 1;
	while (j < i && args->prev != NULL)
	{
		args->transformed = true;
		args = args->prev;
		j++;
	}
	args->transformed = true;
	return (args);
}
