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
	tds->left_root = new_left;
	new_right = new_tds();
	if (new_right == NULL)
		return (1);
	start = add_operator(tds, start, type);
	tds->right_root = new_right;
	if (type == IS_PIPE)
	{
		tds->left_root->is_near_pipe = true;
		tds->right_root->is_near_pipe = true;
	}
	if (create_tds(new_left, start->prev, NULL) == 1)
		return (1);
	if (create_tds(new_right, begin, start->next) == 1)
		return (1);
	return (0);
}

int	priority_loop_for_operator(t_tds *tds, t_token *start, t_token *end, int i)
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
			if (tds_for_operator(tds, start, begin, cat) == 1)
				return (1);
		}
		start = start->prev;
	}
	start = begin;
	if (i < 2 && (priority_loop_for_operator(tds, start, end, (i + 1)) == 1))
		return (1);
	return (0);
}

int	choose_redirection(t_tds *tds, t_token *start, t_token *begin,
		t_tds *new_left)
{
	if (start->prev != NULL)
	{
		if (start->prev->transformed == false)
		{
			new_left = new_tds();
			if (new_left == NULL)
				return (1);
			tds->left_root = new_left;
			if (create_tds(new_left, begin, NULL) == 1)
				return (1);
		}
		else if (start->next->next != NULL)
		{
			if (start->next->next->transformed == false)
			{
				new_left = new_tds();
				if (new_left == NULL)
					return (1);
				tds->left_root = new_left;
				if (create_tds(new_left, begin, NULL) == 1)
					return (1);
			}
		}
	}
	else if (start->prev == NULL)
	{
		if (cmd_in(begin) == false)
			return (0);
		new_left = new_tds();
		if (new_left == NULL)
			return (1);
		start->priority = -1;
		tds->left_root = new_left;
		if (create_tds(new_left, begin, NULL) == 1)
			return (1);
	}
	return (0);
}

int	priority_for_redirection(t_tds *tds, t_token *start)
{
	t_token	*begin;

	begin = start;
	while (start != NULL)
	{
		if (start->priority == 3 && start->transformed == false)
		{
			start = add_redir(tds, start, start->subtype);
			if (choose_redirection(tds, start, begin, NULL) == 1)
				return (1);
		}
		start = start->prev;
	}
	return (0);
}

int	create_tds(t_tds *tds, t_token *start, t_token *end)
{
	if (priority_loop_for_operator(tds, start, end, 0) == 1)
		return (1);
	if (priority_for_redirection(tds, start) == 1)
		return (1);
	while (start != NULL)
	{
		if (start->priority == 4 && start->transformed == false)
			start = add_cmd(tds, start, 0, 0);
		start = start->prev;
	}
	return (0);
}
