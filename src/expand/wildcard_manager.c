#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include "wildcards.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

int	fill_redirection(t_wildcards *token, t_tds *tds)
{
	if (ft_strvlen(token->files) == 1)
	{
		free(tds->cmd);
		tds->cmd = ft_strdup(token->files[0]);
		if (tds->cmd == NULL)
			return (-1);
	}
	else if (ft_strvlen(token->files) > 1)
		tds->is_ambigous = true;
	return (0);
}

int	update_tds_arg(t_wildcards *token, t_tds *tds, char *str)
{
	char **arr;
	int size;
	int i;
	int j;
	int k;

	i = 0;
	j = 0;
	k = 0;
	size = (ft_strvlen(token->files) + ft_strvlen(tds->arg));
	arr = malloc(sizeof(char *) * (size + 1));
	printf("string: %s\n", str);
	while(ft_strncmp(str, tds->arg[i], (ft_strlen(str) + 1)))
	{
		arr[i] = ft_strdup(tds->arg[i]);
		i++;
	}
	k = i;
	if(token->files)
	{
		while(token->files[j])
		{
			arr[k] = ft_strdup(token->files[j]);
			k++;
			j++;
		}
	}
	i++;
	while(tds->arg[i])
	{
		arr[k] = ft_strdup(tds->arg[i]);
		i++;
		k++;
	}
	arr[k] = NULL;
	free_s_array(tds->arg);
	tds->arg = arr;
	print_array(tds->arg);
	return (j);
}

int	update_tds(t_wildcards *token, t_tds *tds, char *str)
{
	if (tds->cat == IS_INFILE || tds->cat == IS_OUTFILE
		|| tds->cat == IS_APPEND)
		return (fill_redirection(token, tds));
	return (update_tds_arg(token, tds, str));
}

int wildcard_monitor(char *str, t_tds *tds)
{
	t_wildcards	*token;
	int index;

	token = init_wildcard_struct(str);
	if(!token)
		return (-1);
	index = update_tds(token, tds, str);
	free_wildcard(token);
	return (index);
}
