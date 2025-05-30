/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   delete_ambigous.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:43:55 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:43:56 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "free.h"
#include "minishell.h"
#include "tokenization.h"

bool	is_in_cmd_root(t_cat cat)
{
	if (cat == IS_HEREDOC)
		return (true);
	if (cat == IS_INFILE)
		return (true);
	if (cat == IS_OUTFILE)
		return (true);
	if (cat == IS_APPEND)
		return (true);
	if (cat == IS_CMD)
		return (true);
	return (false);
}

void	fill_all_ambious(t_tds *head)
{
	if (head->left_root != NULL)
	{
		if (head->is_ambigous == true)
			head->left_root->is_ambigous = true;
		fill_all_ambious(head->left_root);
	}
	if (head->right_root != NULL)
		fill_all_ambious(head->right_root);
}

void	add_is_ambigous(t_tds *it, t_tds *head)
{
	if (it->left_root != NULL)
	{
		if (is_in_cmd_root(head->cat) == false)
			add_is_ambigous(it->left_root, it);
		else
			add_is_ambigous(it->left_root, head);
	}
	if (it->right_root != NULL)
	{
		if (is_in_cmd_root(head->cat) == false)
			add_is_ambigous(it->right_root, it);
		else
			add_is_ambigous(it->right_root, head);
	}
	if ((head->cat == IS_APPEND || head->cat == IS_OUTFILE
			|| head->cat == IS_INFILE || head->cat == IS_HEREDOC)
		&& it->is_ambigous == true)
		head->is_ambigous = true;
}

static void	free_ambigous(t_tds *head)
{
	if (head->left_root != NULL)
	{
		if (head->left_root->is_ambigous == true)
		{
			free_tds(head->left_root);
			head->left_root = NULL;
		}
		else
			free_ambigous(head->left_root);
	}
	if (head->right_root != NULL)
	{
		if (head->right_root->is_ambigous == true)
		{
			free_tds(head->right_root);
			head->right_root = NULL;
		}
		else
			free_ambigous(head->right_root);
	}
}

int	ambigous_manager(t_tds *tds)
{
	add_is_ambigous(tds, tds);
	if (tds->is_ambigous == true)
	{
		free_tds(tds);
		return (1);
	}
	free_ambigous(tds);
	return (0);
}
