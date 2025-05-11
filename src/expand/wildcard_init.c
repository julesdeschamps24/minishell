#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include "wildcards.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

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

t_wildcards	*init_wildcard_struct(char *str)
{
	int			i;
	int nb_token;
	t_wildcards	*new;

	nb_token = token_counter(str);
	new = malloc(sizeof(t_wildcards) * (nb_token + 1));
	if(new == NULL)
		return (NULL);
}
