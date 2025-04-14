#include "libft.h"
#include "minishell.h"
#include "error.h"
#include "tokenization.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static void priority(t_token *args)
{
	if(args->priority == -1)
	{
		if(args->type == OPERATOR)
		{
			if(args->subtype == ELSE)
				args->priority = 0;
			if(args->subtype == AND)
				args->priority = 1;
			if(args->subtype == PIPE)
				args->priority = 2;
		}
		else if(args->type == REDIRECTION)
		{
			args->priority = 3;
			args->next->priority = 3;
		}
		else
			args->priority = 4;
	}
}

static t_token *remove_token(t_token *args, int i)
{
	int j;

	j = 0;
	while(j < i && args->prev != NULL)
	{
		args->prev->next = NULL;
		args = args->prev;
		free(args->next);
	}
	return (args);
}

static t_token *add_cmd(t_tds *new, t_token *args)
{
	int i;
	int j;

	i = 0;
	j = 0;
	while(args != NULL && args->priority == 4)
	{
		i++;
		if(args->prev == NULL)
			break;
		if(args->prev->priority != 4)
			break;
		args = args->prev;
	}
	new->arg = malloc(sizeof(char *) * i + 1);
	if(!new->arg)
	{
		write(2, "ERROR TO MANAGE\n", 16);
		exit(1);
	}
	new->cmd = args->content;
	new->cat = IS_CMD;
	while(j < i)
	{
		new->arg[j] = args->content;
		if(args->next == NULL)
			break;
		args = args->next;
		j++;
	}
	return(remove_token(args, i));
}

static t_token *add_operator(t_tds *new, t_token *args, t_cat op)
{
	new->cat = op;
	new->arg = NULL;
	new->cmd = NULL;
	return (args = remove_token(args, 1));
}

static t_token *add_redir(t_tds *new, t_token *args, t_subtype sub)
{
	if(sub == HEREDOC)
		new->cat = IS_HEREDOC;
	if(sub == R_IN)
	{
		new->cat = IS_INFILE;
		new->fd_rr = args->content;
	}
	if(sub == R_OUT)
	{
		new->cat = IS_OUTFILE;
		new->fd_ww = args->content;
	}
	if(sub == APPEND)		
	{
		new->cat = IS_OUTFILE;
		new->fd_ww = args->content;
	}
	return (remove_token(args, 2));
}

static t_tds *new_tds()
{
	t_tds *new;

	new = malloc(sizeof(t_tds) * 1);	
	if(!new)
	{
		//TODO MANAGE ERROR
		_exit(1);
	}
	new->arg = NULL;
	new->cat = NULL;
	new->cmd = NULL;
	new->fd_r = -2;
	new->fd_rr = NULL;
	new->fd_w = -2;
	new->fd_ww = NULL;
	new->left_root = NULL;
	new->right_root = NULL;
	return (new);
}

void	append_tds(t_tds *new)
{

	if (new == NULL)
	{
		new = new_tds();
		if (!new)
		{
			exit_msg(MEM_ALLOC_MSG, NULL, 0, 0);
		}
	}
	else
	{
		it = last_token(*tok);
		new = new_token(content, data, (*tok)->head);
		if (!new)
		{
			free(content);
			exit_msg(MEM_ALLOC_MSG, (&(**tok)), 1, 1);
		}
		it->next = new;
		new->prev = it;
	}
}

static t_tds	*start_tds(t_token *args)
{
	t_tds	*new;

	new = NULL;
	// new = malloc(sizeof(t_tds) * 1);
	// if (!new)
		// return (NULL);
	while(args->prev != NULL)
	{
		//recursive pour division des roots
		append_tds(new);
		if(args->priority == 0)
			args = add_operator(new, args, IS_OR);
		else if(args->priority == 1)
			args = add_operator(new, args, IS_AND);
		else if(args->priority == 2)
			args = add_operator(new, args, IS_PIPE);
		else if(args->priority == 3)
			args = add_redir(new, args, args->prev->subtype);
		else 
			args = add_cmd(new, args);
		// if(new->left_root == NULL && new->right_root == NULL)
		// {
			// 
		// }
	}
	// new->cmd;
	// new->fd_r;
	// new->fd_rr;
	// new->fd_w;
	// new->fd_ww;
	// new->left_root = NULL;
	// new->right_root = NULL;
	return (new);
}


void	tree_setup(t_token *args, t_data *data)
{
	t_tds *tds;

	while(args != NULL)
	{
		priority(args);
		if(args->next == NULL)
			break;
		args = args->next;
	}
	tds = start_tds(args);
	// printf("%s\n", last->content);
	// init_tree(args->head);
	// tree = built_tree(start, NULL);
	// data->tds = duplicate_tree(tree);
	// free_tree(tree);
}
