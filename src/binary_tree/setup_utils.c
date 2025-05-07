#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

bool	cmd_in(t_token *start)
{
	bool	is_cmd;

	is_cmd = false;
	while (start != NULL)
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
