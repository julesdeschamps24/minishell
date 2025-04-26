#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// int tds_for_operator(t_tds *tds, t_token *start, t_token *end, int situation)
// {
	// t_tds	*new_left;
	// t_tds	*new_right;
	// t_token	*begin;
	// t_cat type;
	// 
	// begin = start;
	// if(situation == 0)
		// type = IS_OR;
	// if(situation == 1)
		// type = IS_AND;
	// if(situation == 2)
		// type = IS_PIPE;
	// new_left = new_tds();
	// if(!new_left)
		// return (err_msg(MEM_ALLOC_MSG, NULL, 0, 0));
	// new_right = new_tds();
	// if(!new_right)
		// return (err_msg(MEM_ALLOC_MSG, NULL, 0, 0));
	// while (start != end && start != NULL)
	// {
		// if (start->priority == 0 && start->transformed == false)
		// {
			// start = add_operator(tds, start, IS_OR);
			// tds->left_root = new_left;
			// tds->right_root = new_right;
			// create_tds(new_left, start->prev, NULL);
			// create_tds(new_right, begin, start->next);
			// return (0);
			// is_pass = true;
		// }
		// start = start->prev;
	// }
	// return (2);
// }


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
	while (start != NULL && is_pass == false)
	{
		if (start->priority == 1 && start->transformed == false)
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
	while (start != NULL && is_pass == false)
	{
		if (start->priority == 2 && start->transformed == false)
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
