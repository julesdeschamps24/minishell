#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include "wildcards.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

int str_size(char *str, int *i)
{
	int size;

	size = 0;
	while(str[(*i)] == '*')
		(*i)++;
	while(str[(*i)] && str[(*i)] != '*')
	{
		(*i)++;
		size++;
	}
	return (size);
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
