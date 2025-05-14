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
			return (1);
	}
	else if (ft_strvlen(token->files) > 1)
		tds->is_ambigous = true;
	return (0);
}

int	update_tds_arg(t_wildcards *token, t_tds *tds, char *str)
{
	char	**arr;
	int i;
	int j;
	int k;

	i = 0;
	j = 0;
	arr = malloc(sizeof(char *) * (ft_strvlen(token->files)
				+ ft_strvlen(tds->arg) + 1));
	while(ft_strncmp(str, tds->arg[i], (ft_strlen(str) + 1)) != 0 && tds->arg[i])
	{
		arr[i] = ft_strdup(tds->arg[i]); 
		if(arr[i] == NULL)
			return (1);
		i++;
	}
	k = i;
	if(token->files != NULL)
	{
		while(token->files[j])
		{
			arr[k] = ft_strdup(token->files[j]);
			if(arr[k] == NULL)
				return (1);
			j++;
			k++;
		}
	}
	while(tds->arg[i])
	{
		arr[k] = ft_strdup(tds->arg[i]);
		if(arr[k] == NULL)
			return (1);
		i++;
		k++;
	}
	arr[k] = NULL;
	print_array(arr);
	free(tds->arg);
	tds->arg = arr;
	return (0);
}

int	update_tds(t_wildcards *token, t_tds *tds, char *str)
{
	if (tds->cat == IS_INFILE || tds->cat == IS_OUTFILE
		|| tds->cat == IS_APPEND)
		return (fill_redirection(token, tds));
	if (update_tds_arg(token, tds, str) == 1)
		return (1);
	return (0);
}

char	*wildcard_monitor(char *str, t_tds *tds)
{
	char		*tmp;
	t_wildcards	*token;

	tmp = ft_strdup(str);
	token = init_wildcard_struct(str);
	update_tds(token, tds, str);
	free_wildcard(token);
	free(str);
	return (tmp);
}
