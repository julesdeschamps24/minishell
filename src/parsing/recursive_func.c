#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void	tds_for_operator(t_tds *tds, t_token *start, t_token *begin, t_cat type)
{
	t_tds	*new_left;
	t_tds	*new_right;

	new_left = new_tds();
	if(new_left == NULL)
		return;
	new_right = new_tds();
	if(new_right == NULL)
		return;
	start = add_operator(tds, start, type);
	tds->left_root = new_left;
	tds->right_root = new_right;
	create_tds(new_left, start->prev, NULL);
	create_tds(new_right, begin, start->next);
}

void	create_tds(t_tds *tds, t_token *start, t_token *end)
{
	t_tds	*new_left;
	t_tds	*new_right;
	t_token	*begin;
	bool	is_pass;

	is_pass = false;
	begin = start;
	new_left = new_tds();
	new_right = new_tds();
	while (start != end && start != NULL)
	{
		if (start->priority == 0 && start->transformed == false)
		{
			tds_for_operator(tds, start, begin, IS_OR);
				is_pass = true;
		}
		start = start->prev;
	}
	start = begin;
	while (start != NULL && is_pass == false)
	{
		if (start->priority == 1 && start->transformed == false)
		{
			tds_for_operator(tds, start, begin, IS_AND);
			is_pass = true;
		}
		start = start->prev;
	}
	start = begin;
	while (start != NULL && is_pass == false)
	{
		if (start->priority == 2 && start->transformed == false)
		{
			tds_for_operator(tds, start, begin, IS_PIPE);
			is_pass = true;
		}
		start = start->prev;
	}
	start = begin;
	while (start != NULL && is_pass == false)
	{
		if (start->priority == 3 && start->transformed == false)
		{
			start = add_redir(tds, start, start->subtype);
			if (start->prev != NULL)
			{
				if (start->prev->transformed == false)
				{
					tds->left_root = new_left;
					create_tds(new_left, start->prev, NULL);
				}
			}
			if (start->next != NULL)
			{
				if (start->next->transformed == false)
				{
					tds->right_root = new_right;
					create_tds(new_right, begin, start->next);
				}
				else if(start->next->next != NULL)
				{
					if (start->next->next->transformed == false)
					{
						tds->left_root = new_left;
						create_tds(new_left, begin, start->next);
					}
				}
			}
			is_pass = true;
		}
		start = start->prev;
	}
	start = begin;
	while (start != NULL && is_pass == false)
	{
		if (start->priority == 4 && start->transformed == false)
		{
			start = add_cmd(tds, start);
			if (start->prev != NULL && start->next != NULL)
			{
				if (start->prev->transformed == false)
				{
					tds->left_root = new_left;
					create_tds(new_left, start->prev, NULL);
				}
			}
			if (start->prev != NULL && start->next != NULL)
			{
				if (start->next->transformed == false)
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
