#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include "wildcards.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

bool	wildcard_in(char *str)
{
	int		i;
	t_state	state;

	i = 0;
	state = NORMAL;
	while (str[i])
	{
		state = define_state(str[i], state);
		if (str[i] == '*' && state == NORMAL)
			return (true);
		i++;
	}
	return (false);
}

char *wildcard_monitor(char *str, t_tds *tds)
{
	char *tmp;
	t_wildcards *token;

	tmp = ft_strdup(str);
	token = init_wildcard_struct(str);
	free_wildcard(token);
	free(str);
	return (tmp);
}
