#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

t_tds	*new_tds(void)
{
	t_tds	*new;

	new = ft_calloc(sizeof(t_tds), 1);
	if (!new)
		return (NULL);
	new->fd_r = -2;
	new->fd_w = -2;
	return (new);
}

static t_token	*args_size(t_token *args, int *i)
{
	while (args != NULL && args->priority == 4)
	{
		(*i)++;
		if (args->prev == NULL)
			break ;
		if (args->prev->priority != 4)
			break ;
		args = args->prev;
	}
	return (args);
}

static int	init_new_cmd(t_token *args, t_tds *new, int size)
{
	new->cat = IS_CMD;
	new->arg = malloc(sizeof(char *) * (size + 1));
	if (!new->arg)
		return (1);
	new->cmd = ft_strdup(args->content);
	if (!new->cmd)
		return (1);
	return (0);
}

t_token	*add_cmd(t_tds *new, t_token *args)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	args = args_size(args, &i);
	if (init_new_cmd(args, new, i) == 1)
		return (NULL);
	while (j < i)
	{
		new->arg[j] = ft_strdup(args->content);
		if (!new->arg[j])
			return (NULL);
		j++;
		if (args->next == NULL)
			break ;
		if (args->next->priority != 4)
			break ;
		args = args->next;
	}
	new->arg[j] = NULL;
	return (update_token(args, i));
}

t_token	*add_redir(t_tds *new, t_token *args, t_subtype sub)
{
	new->cmd = ft_strdup(args->content);
	if (new->cmd == NULL)
		return (NULL);
	if (sub == HEREDOC)
		new->cat = IS_HEREDOC;
	else if (sub == R_IN)
	{
		new->cat = IS_INFILE;
		new->fd_rr = new->cmd;
	}
	else if (sub == R_OUT)
	{
		new->cat = IS_OUTFILE;
		new->fd_ww = new->cmd;
	}
	else
	{
		new->cat = IS_APPEND;
		new->fd_ww = args->content;
	}
	return (update_token(args, 2));
}
