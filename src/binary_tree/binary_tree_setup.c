#include "error.h"
#include "free.h"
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
			if (args->subtype == ELSE || args->subtype == AND)
				args->priority = 0;
			if (args->subtype == PIPE)
				args->priority = 1;
		}
		else if (args->type == REDIRECTION)
		{
			args->priority = 2;
			args->next->priority = 2;
			args->next->subtype = args->subtype;
		}
		else if(args->state == PARENTHESES)
			args->priority = 4;
		else
			args->priority = 3;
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
		return (error_msg(MEM_ALLOC_MSG, args->head, 3));
	if (create_tds(head, args, NULL) == 1)
	{
		free_token(args->head);
		return (error_msg(MEM_ALLOC_MSG, head, 4));
	}
	data->tds = head;
	return (0);
}
