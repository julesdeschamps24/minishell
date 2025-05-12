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

int	size_need_for_files(t_wildcards *token, char *str)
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
		if (entry->d_name[0] != '.' && (pattern_matching(str, entry->d_name,
					token) == true))
			size++;
		entry = readdir(dir);
	}
	closedir(dir);
	return (size);
}

int	fill_files(t_wildcards *token, char *str)
{
	int				i;
	DIR				*dir;
	struct dirent	*entry;

	i = 0;
	dir = opendir("./");
	if (dir == NULL)
		return (1);
	entry = readdir(dir);
	while (entry != NULL)
	{
		if (entry->d_name[0] != '.' && (pattern_matching(str, entry->d_name,
					token) == true))
		{
			token->files[i] = ft_strdup(entry->d_name);
			if (token->files[i] == NULL)
				return (1);
			i++;
		}
		entry = readdir(dir);
	}
	token->files[i] = NULL;
	closedir(dir);
	return (0);
}

int	add_files(t_wildcards *token)
{
	int	i;
	int	size;
	int	limit;

	i = 0;
	limit = token->nb_token;
	while (i < limit)
	{
		size = size_need_for_files((token + i), (token + i)->str);
		(token + i)->files = malloc(sizeof(char *) * (size + 1));
		if ((token + i)->files == NULL)
			return (1);
		if (fill_files((token + i), (token + i)->str) == 1)
			return (1);
		print_array((token + i)->files);
		i++;
	}
	return (0);
}
