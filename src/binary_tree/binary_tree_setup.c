#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static void	priority(t_token *args)
{
	if (args->priority == -1)
	{
		if (args->type == OPERATOR)
		{
			if (args->subtype == ELSE)
				args->priority = 0;
			if (args->subtype == AND)
				args->priority = 1;
			if (args->subtype == PIPE)
				args->priority = 2;
		}
		else if (args->type == REDIRECTION)
		{
			args->priority = 3;
			args->next->priority = 3;
			args->next->subtype = args->subtype;
		}
		else
			args->priority = 4;
	}
}

int	tree_setup(t_token *args, t_data *data)
{
	t_tds	*head;

	while (args != NULL)
	{
		priority(args);
		if (args->next == NULL)
			break ;
		args = args->next;
	}
	head = new_tds();
	if (!head)
		return (err_msg(MEM_ALLOC_MSG, args->head, 3));
	if (create_tds(head, args, NULL) == 1)
	{
		free_token(args->head);
		return (err_msg(MEM_ALLOC_MSG, head, 4));
	}
	free_token(args->head);
	// data->tds = head;
	if(manage_env_expend(head, data) == 0)
		free_tds(head);
	return (0);
}
