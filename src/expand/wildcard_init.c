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

int	cut_token(t_wildcards *token, char *str, int nb_token)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (i < nb_token)
	{
		(token + i)->str = extract_token(str, &j, token, i);
		if ((token + i)->str == NULL)
			return (1);
		(token + i)->nb_token = nb_token;
		i++;
	}
	return (0);
}

// path a peu-etre gerer
int	size_need_for_files(char *str)
{
	int				size;
	DIR				*dir;
	struct dirent	*entry;

	size = 0;
	dir = opendir("./");
	if (dir == NULL)
		return (1);
	entry = readdir(dir);
	while (entry != NULL)
	{
		if (entry->d_name[0] != '.')
			size++;
		entry = readdir(dir);
	}
	closedir(dir);
	return (size);
}

int	add_files(t_wildcards *token)
{
	DIR				*dir;
	int				size;
	struct dirent	*entry;

	size = size_need_for_files(token->str);
	return (size);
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
}
