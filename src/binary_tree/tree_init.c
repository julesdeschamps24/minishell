/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tree_init.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/18 03:16:53 by judescha          #+#    #+#             */
/*   Updated: 2025/06/18 03:16:54 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include <stdio.h>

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

	begin = start;
	while (start != end && start != NULL)
	{
		if (i == 0 && start->priority == 0)
		{
			if (start->subtype == ELSE)
				cat = IS_OR;
			else
				cat = IS_AND;
		}
		else
			cat = IS_PIPE;
		if (start->priority == i && start->transformed == false)
		{
			if (tds_for_operator(tds, start, begin, cat) == 1)
				return (1);
		}
		start = start->prev;
	}
	if (i < 1 && (priority_loop_for_operator(tds, begin, end, (i + 1)) == 1))
		return (1);
	return (0);
}

int	manage_no_cmd(t_tds *tds, t_token *start, t_token *begin)
{
	int	occ;
	int	i;

	i = 0;
	occ = redirection_counter(begin);
	while (i < (occ - 1))
	{
		start = assign_redirection(tds, start, start->subtype);
		tds->left_root = new_tds();
		if (tds->left_root == NULL)
			return (1);
		tds = tds->left_root;
		start = start->prev;
		i++;
	}
	assign_redirection(tds, start, start->subtype);
	return (0);
}

int	add_redirection(t_tds *tds, t_token *token)
{
	t_token	*begin;

	begin = token;
	if (cmd_in(token) == false)
	{
		if (manage_no_cmd(tds, token, begin) == 1)
			return (1);
		return (0);
	}
	while (token != NULL && token->priority >= 2)
	{
		if (token->priority == 2)
		{
			token = assign_redirection(tds, token, token->subtype);
			tds->left_root = new_tds();
			if (tds->left_root == NULL)
				return (1);
			tds = tds->left_root;
		}
		token = token->prev;
	}
	token = add_cmd(tds, begin, 0, 0);
	if (token == NULL)
		return (1);
	return (0);
}

int	create_tds(t_tds *tds, t_token *start, t_token *end)
{
	if (priority_loop_for_operator(tds, start, end, 0) == 1)
		return (1);
	if (start->priority >= 2 && start->priority < 4
		&& start->transformed == false)
	{
		if (add_redirection(tds, start) == 1)
			return (1);
	}
	if (start->priority == 4 && tds->cat == 0)
	{
		if (init_parenthesis(tds, start) == 1)
			return (1);
	}
	return (0);
}
