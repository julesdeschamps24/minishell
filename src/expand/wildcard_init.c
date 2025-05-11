#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include "wildcards.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int token_counter(char *str)
{
	int i;
	int size;

	i = 0;
	size = 0;
	while(str[i])
	{
		if(str[i] == '*')
			size++;
		i++;
	}
	// if(str[0] == '*' && st)
}

t_wildcards *init_wildcard_struct(char *str)
{
	int i;
	int size;
	t_wildcards *new;
	
	size = token_counter(str);
}
