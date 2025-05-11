#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include "wildcards.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>


int cut_token(t_wildcards *token, char *str, int nb_token)
{
	int i;
	int j;

	i = 0;
	j = 0;
	int size;
	while(i < nb_token)
	{
		size = str_size(str, &j);
		(token + i)->str = malloc(sizeof(char) * (size + 1));
		printf("ici: %d | %d\n", size, j);
		i++;
	}
	return (0);
}

t_wildcards	*init_wildcard_struct(char *str)
{
	int			i;
	int nb_token;
	t_wildcards	*new;

	nb_token = token_counter(str);
	new = calloc(sizeof(t_wildcards), (nb_token + 1));
	if(new == NULL)
		return (NULL);
	if(cut_token(new, str, nb_token) == 1)
		return (NULL);
}
