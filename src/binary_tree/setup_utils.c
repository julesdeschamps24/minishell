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
