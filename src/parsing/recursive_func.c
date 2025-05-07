#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int	tds_for_operator(t_tds *tds, t_token *start, t_token *begin, t_cat type)
{
	t_tds	*new_left;
	t_tds	*new_right;

	new_left = new_tds();
	if (new_left == NULL)
		return (1);
	new_right = new_tds();
	if (new_right == NULL)
	{
		free(new_left);
		return (1);
	}
	start = add_operator(tds, start, type);
	tds->left_root = new_left;
	tds->right_root = new_right;
	if (type == IS_PIPE)
	{
		tds->left_root->is_near_pipe = true;
		tds->right_root->is_near_pipe = true;
	}
	create_tds(new_left, start->prev, NULL);
	create_tds(new_right, begin, start->next);
	return (0);
}

int	priority_loop_for_operator(t_tds *tds, t_token *start, t_token *end,
		int i)
{
	t_token	*begin;
	t_cat	cat;

	if (i == 0)
		cat = IS_OR;
	else if (i == 1)
		cat = IS_AND;
	else
		cat = IS_PIPE;
	begin = start;
	while (start != end && start != NULL)
	{
		if (start->priority == i && start->transformed == false)
		{
			if(tds_for_operator(tds, start, begin, cat) == 1)
				return (1);
		}
		start = start->prev;
	}
	start = begin;
	if (i < 2)
		priority_loop_for_operator(tds, start, end, (i + 1));
	return (0);
}

void	priority_for_redirection(t_tds *tds, t_token *start)
{
	t_tds	*new_left;
	t_token	*begin;
	bool	is_cmd;

	is_cmd = false;
	begin = start;
	new_left = new_tds();
	if (new_left == NULL)
		return ;
	while (start != NULL)
	{
		if (start->priority == 4)
			is_cmd = true;
		start = start->prev;
	}
	start = begin;
	while (start != NULL)
	{
		if (start->priority == 3 && start->transformed == false)
		{
			start = add_redir(tds, start, start->subtype);
			if (start->prev != NULL)
			{
				if (start->prev->transformed == false)
				{
					tds->left_root = new_left;
					create_tds(new_left, begin, NULL);
				}
			}
			else if (start->prev == NULL)
			{
				if (start->priority == 3)
				{
					start->transformed = false;
					start->priority = -1;
				}
				if (start->transformed == false && is_cmd == true)
				{
					start->transformed = true;
					tds->left_root = new_left;
					create_tds(new_left, begin, NULL);
				}
			}
		}
		start = start->prev;
	}
}

int	create_tds(t_tds *tds, t_token *start, t_token *end)
{
	t_token	*begin;

	begin = start;
	if(priority_loop_for_operator(tds, start, end, 0) == 1)
		return (err_msg(MEM_ALLOC_MSG, start->head, 3, 0));
	priority_for_redirection(tds, start);
	while (start != NULL)
	{
		if (start->priority == 4 && start->transformed == false)
			start = add_cmd(tds, start);
		start = start->prev;
	}
	return (0);
}
