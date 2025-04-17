#include "libft.h"
#include "minishell.h"
#include "error.h"
#include "tokenization.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// void	append_tds(t_tds *new)
// {
// 
	// if (new == NULL)
	// {
		// new = new_tds();
		// if (!new)
		// {
			// exit_msg(MEM_ALLOC_MSG, NULL, 0, 0);
		// }
	// }
	// else
	// {
		// it = last_token(*tok);
		// new = new_token(content, data, (*tok)->head);
		// if (!new)
		// {
			// free(content);
			// exit_msg(MEM_ALLOC_MSG, (&(**tok)), 1, 1);
		// }
		// it->next = new;
		// new->prev = it;
	// }
// }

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
			args->next->subtype = args->subtype;
		}
		else
			args->priority = 4;
	}
}

static t_token *remove_token(t_token *args, int i)
{
	int j;

	j = 1;
	while(j < i && args->prev != NULL)
	{
		args->transformed = true;
		args = args->prev;
	}
	args->transformed = true;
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
		j++;
		if(args->next == NULL)
			break;
		if(args->next->priority != 4)
			break;
		args = args->next;
	}
	new->arg[j] = NULL;
	return(remove_token(args, i));
}

static t_token *add_operator(t_tds *new, t_token *args, t_cat op)
{
	new->cat = op;
	new->arg = NULL;
	new->cmd = NULL;
	return (remove_token(args, 1));
}

static t_token *add_redir(t_tds *new, t_token *args, t_subtype sub)
{
	new->cmd = args->content;
	if(sub == HEREDOC)
		new->cat = IS_HEREDOC;
	else if(sub == R_IN)
	{
		new->cat = IS_INFILE;
		new->fd_rr = args->content;
	}
	else if(sub == R_OUT)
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
	// new->cat = NULL;
	new->cmd = NULL;
	new->fd_r = -2;
	new->fd_rr = NULL;
	new->fd_w = -2;
	new->fd_ww = NULL;
	new->left_root = NULL;
	new->right_root = NULL;
	return (new);
}

static t_tds	*start_tds(t_token *args)
{
	t_tds	*new;

	new = NULL;
	new = malloc(sizeof(t_tds) * 1);
	if (!new)
		return (NULL);
		//recursive pour division des roots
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
	// new->cmd;
	// new->fd_r;
	// new->fd_rr;
	// new->fd_w;
	// new->fd_ww;
	// new->left_root = NULL;
	// new->right_root = NULL;
	return (new);
}

void create_tds(t_tds *tds, t_token *start , t_token *end)
{
	t_tds *new_left;
	t_tds *new_right;
	t_token *begin;
	bool is_pass;
	
	is_pass = false;
	begin = start;
	new_left = new_tds();
	new_right = new_tds();
	while(start != end && start != NULL)
	{
		if(start->priority == 0 && start->transformed == false)
		{
			start = add_operator(tds, start, IS_OR);
			tds->left_root = new_left;
			tds->right_root = new_right;
			create_tds(new_left, start->prev, NULL);
			create_tds(new_right, begin, start->next);
			is_pass = true;
		}
		start = start->prev;
	}
	start = begin;
	while(start != NULL && is_pass == false)
	{
		if(start->priority == 1 && start->transformed == false)
		{
			start = add_operator(tds, start, IS_AND);
			tds->left_root = new_left;
			tds->right_root = new_right;
			create_tds(new_left, start->prev, NULL);
			create_tds(new_right, begin, start->next);
			is_pass = true;
		}
		start = start->prev;
	}
	start = begin;
	while(start != NULL && is_pass == false)
	{
		if(start->priority == 2 && start->transformed == false)
		{
			start = add_operator(tds, start, IS_PIPE);
			tds->left_root = new_left;
			tds->right_root = new_right;
			create_tds(new_left, start->prev, NULL);
			create_tds(new_right, begin, start->next);
			is_pass = true;
		}
		start = start->prev;
	}
	start = begin;
	while(start != NULL && is_pass == false)
	{
		if(start->priority == 3 && start->transformed == false)
		{
			start = add_redir(tds, start, start->subtype);
			if(start->prev != NULL && start->next != NULL)
			{
				if(start->prev->transformed == false)
				{
					tds->left_root = new_left;
					create_tds(new_left, start->prev, NULL);
				}
			}
			if(start->prev != NULL && start->next != NULL)
			{
				if(start->next->transformed == false)
				{
					tds->right_root = new_right;
					create_tds(new_right, begin, start->next);
				}
			}
			is_pass = true;
		}
		start = start->prev;
	}	
	start = begin;
	while(start != NULL && is_pass == false)
	{
		if(start->priority == 4 && start->transformed == false)
		{
			start = add_cmd(tds, start);
			if(start->prev != NULL && start->next != NULL)
			{
				if(start->prev->transformed == false)
				{
					tds->left_root = new_left;
					create_tds(new_left, start->prev, NULL);
				}
			}
			if(start->prev != NULL && start->next != NULL)
			{
				if(start->next->transformed == false)
				{
					tds->right_root = new_right;
					create_tds(new_right, begin, start->next);
				}
			}
			is_pass = true;
		}
		start = start->prev;
	}
}

void print_tds(t_tds *tds)
{
	int i;

	i = 0;
	if(tds->cat == IS_CMD)
	{
		while (tds->arg[i])
		{
			printf("   cat: %d | cmd: %s\n", tds->cat, tds->arg[i]);
			i++;
		}
	}
	else
	{

		printf("   cat: %d | cmd: %s\n", tds->cat, tds->cmd);
	}
	if(tds->left_root != NULL)
	{
		printf("  //");
		print_tds(tds->left_root);
	}
	if(tds->right_root != NULL)
	{
		printf("   \\\\");
		print_tds(tds->right_root);
	}
}

void	tree_setup(t_token *args, t_data *data)
{
	t_tds *head;

	while(args != NULL)
	{
		priority(args);
		if(args->next == NULL)
			break;
		args = args->next;
	}
	head = new_tds();
	create_tds(head, args, NULL);
	// printf("%s\n", head->left_root->right_root->cmd);
	print_tds(head);
}
