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

int	token_counter(char *str)
{
	int	i;
	int	size;

	i = 0;
	size = 0;
	while (str[i])
	{
		if (str[i] != '*' && str[i] != '\0')
		{
			while (str[i] != '*' && str[i] != '\0')
				i++;
			size++;
		}
		else
		{
			while (str[i] == '*')
				i++;
		}
	}
	return (size);
}
