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

	new = malloc(sizeof(t_tds) * 1);
	if (!new)
		return (NULL);
	new->arg = NULL;
	new->cmd = NULL;
	new->fd_r = -2;
	new->fd_rr = NULL;
	new->is_near_pipe = false;
	new->fd_w = -2;
	new->fd_ww = NULL;
	new->left_root = NULL;
	new->right_root = NULL;
	return (new);
}

static t_token	*remove_token(t_token *args, int i)
{
	int	j;

	j = 1;
	while (j < i && args->prev != NULL)
	{
		args->transformed = true;
		args = args->prev;
		j++;
	}
	args->transformed = true;
	return (args);
}

t_token	*add_cmd(t_tds *new, t_token *args)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (args != NULL && args->priority == 4)
	{
		i++;
		if (args->prev == NULL)
			break ;
		if (args->prev->priority != 4)
			break ;
		args = args->prev;
	}
	new->arg = malloc(sizeof(char *) * (i + 1));
	if (!new->arg)
	{
		write(2, "ERROR TO MANAGE\n", 16);
		exit(1);
	}
	new->cmd = args->content;
	new->cat = IS_CMD;
	while (j < i)
	{
		new->arg[j] = args->content;
		j++;
		if (args->next == NULL)
			break ;
		if (args->next->priority != 4)
			break ;
		args = args->next;
	}
	new->arg[j] = NULL;
	return (remove_token(args, i));
}

t_token	*add_operator(t_tds *new, t_token *args, t_cat op)
{
	new->cat = op;
	new->arg = NULL;
	new->cmd = NULL;
	return (remove_token(args, 1));
}

t_token	*add_redir(t_tds *new, t_token *args, t_subtype sub)
{
	new->cmd = args->content;
	if (sub == HEREDOC)
		new->cat = IS_HEREDOC;
	else if (sub == R_IN)
	{
		new->cat = IS_INFILE;
		new->fd_rr = args->content;
	}
	else if (sub == R_OUT)
	{
		new->cat = IS_OUTFILE;
		new->fd_ww = args->content;
	}
	else
	{
		new->cat = IS_APPEND;
		new->fd_ww = args->content;
	}
	return (remove_token(args, 2));
}
