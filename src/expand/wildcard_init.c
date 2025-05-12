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

// path a peu-etre gerer
//
// if()
//
bool	pattern_matching(char *str, char *file, t_wildcards *token)
{
	if(token->is_start == true)
	{
		if(ft_strncmp(str, file, ft_strlen(str)) == 0)
			return (true);
	}
	if(token->is_middle == true)
	{
		if(ft_strnstr(file, str, ft_strlen(file)) != NULL)
		{
			// printf("%s\n", file);
			return (true);
		}
	}
	return (false);
}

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

int	add_files(t_wildcards *token)
{
	DIR				*dir;
	int				size;
	int				i;
	struct dirent	*entry;

	i = 0;
	size = size_need_for_files((token + i), (token + i)->str);
	return (0);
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
	return (new);
}
