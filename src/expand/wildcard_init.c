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

void	restore_array(char **array, char *delete)
{
	int	i;

	i = 0;
	while (array[i])
	{
		if (ft_strncmp(array[i], delete, (ft_strlen(delete) + 1)) == 0)
		{
			free(array[i]);
			break ;
		}
		i++;
	}
	while (array[i + 1])
	{
		array[i] = array[i + 1];
		i++;
	}
	array[i] = NULL;
}

void	pattern_recogniton(t_wildcards *head, t_wildcards *it)
{
	int		i;
	int		j;
	bool	match;

	i = 0;
	while (head->files[i])
	{
		match = false;
		j = 0;
		while (it->files[j])
		{
			if (ft_strncmp(head->files[i], it->files[j],
					(ft_strlen(head->files[i]) + 1)) == 0)
				match = true;
			j++;
		}
		if (match == false)
		{
			restore_array(head->files, head->files[i]);
			i--;
		}
		i++;
	}
}

void	sort_wildcards(t_wildcards *token)
{
	int	i;
	int	limit;

	i = 1;
	limit = token->nb_token;
	while (i < limit)
	{
		pattern_recogniton((token + 0), (token + i));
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
