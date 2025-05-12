#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include "wildcards.h"
#include <dirent.h>
#include <errno.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>

// void restore_array(char **array, char *delete)
// {
// 
// }



void compare_tokens(t_wildcards *head, t_wildcards *it)
{
	int i;
	int j;
	bool match;

	i = 0;
	while(head->files[i])
	{
		match = false;
		j = 0;
		while(it->files[j])
		{
			if(are_same(head->files[i], it->files[j]) == true)
				match = true;
			j++;
		}
		if(match == false)
			restore_array(head->files, head->files[i]);
		i++;
	}
}

void sort_wildcards(t_wildcards *token)
{
	int i;
	int limit;

	i = 1;
	limit = token->nb_token;
	while(i < limit)
	{
		compare_tokens((token + 0), (token + i));
		i++;
	}
}

t_wildcards	*init_wildcard_struct(char *str)
{
	int			nb_token;
	t_wildcards	*new;

	nb_token = token_counter(str);
	new = calloc(sizeof(t_wildcards), (nb_token + 1));
	if (new == NULL)
		return (NULL);
	if (cut_token(new, str, nb_token) == 1)
		return (NULL);
	if (add_files(new) == 1)
		return (NULL);
	sort_wildcards(new);
	return (new);
}
