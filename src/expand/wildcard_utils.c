#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include "wildcards.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

int	str_size(char *str, int i)
{
	int	size;

	size = 0;
	while (str[i] == '*')
		i++;
	while (str[i] && str[i] != '*')
	{
		i++;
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

void	wildcard_position(char *str, int j, t_wildcards *data, int i)
{
	int	start;

	start = j;
	while (str[j] == '*')
		j++;
	while (str[j] && str[j] != '*')
		j++;
	if (str[start] == '*' && str[j] == '*')
		(data + i)->is_middle = true;
	else if (str[start] == '*')
		(data + i)->is_start = true;
	else
		(data + i)->is_end = true;
}

char	*extract_token(char *str, int *j, t_wildcards *data_token, int k)
{
	int		size;
	char	*token;
	int		i;

	i = 0;
	size = str_size(str, (*j));
	wildcard_position(str, (*j), data_token, k);
	token = malloc(sizeof(char) * (size + 1));
	while (str[(*j)] == '*')
		(*j)++;
	while (str[(*j)] && str[(*j)] != '*')
	{
		token[i] = str[(*j)];
		(*j)++;
		i++;
	}
	token[i] = '\0';
	return (token);
}
