/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tds_exec.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:43:27 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 17:37:33 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "minishell.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void	manage_parenthesis(t_tds *tds, t_data *data)
{
	char	*tmp;

	tmp = ft_strdup(tds->cmd);
	if (!tmp)
		return ;
	subshell(tmp, data, tds);
	free(tmp);
}

bool	is_redirection(t_cat cat)
{
	if (cat == IS_HEREDOC || cat == IS_INFILE || cat == IS_OUTFILE
		|| cat == IS_APPEND)
		return (true);
	return (false);
}

int	counter_for_redirection(t_tds *tds)
{
	int	i;

	i = 0;
	while (tds && tds->cat != IS_CMD && is_redirection(tds->cat) == true)
	{
		i++;
		tds = tds->left_root;
	}
	return (i);
}

t_tds	*set_redirection(t_tds *tds, t_data *data)
{
	int					i;
	int					redir_count;
	t_tds				*save;
	t_tds				*last;
	const manager_func	managers[9] = {manage_cmd, manage_pipe, manage_or,
			manage_and, manage_infile, manage_outfile, manage_here_doc,
			manage_parenthesis, manage_append};

	save = tds;
	last = NULL;
	i = 0;
	redir_count = counter_for_redirection(tds);
	tds = save;
	while (i < redir_count)
	{
		while (i < redir_count - 1)
		{
			tds = tds->left_root;
			i++;
		}
		if (last == NULL)
			last = tds;
		managers[tds->cat](tds, data);
		if (g_status_signal != 0)
			return (tds);
		i = 0;
		redir_count--;
		if(tds->code_exit != 0)
		{
			printf("%s\n", tds->cmd);
			save->code_exit = tds->code_exit;
			save = tds;
			save->code_exit = tds->code_exit;
			while (tds->left_root && tds->cat != IS_CMD && is_redirection(tds->cat) == true)
				tds = tds->left_root;
			if(tds->left_root == NULL)
				return (tds);
			tds->left_root->code_exit = save->code_exit;
			return (tds);
		}
		if (i == redir_count)
		{
			if (last->left_root)
			{
				last->left_root->infile = tds->infile;
				last->left_root->fd_r = tds->fd_r;
				if(last->left_root->cat == IS_HEREDOC)
					last->left_root->is_here_doc = true;
			}
			else if(tds->cat == IS_HEREDOC)
				free(tds->infile);
			tds = last;
			break ;
		}
		if (tds->cat == IS_HEREDOC)
		{
			close(tds->fd_r);
			unlink(tds->infile);
			free(tds->infile);
		}
		tds = save;
	}
	return (tds);
}

int	tds_exec(t_tds *tds, t_data *data)
{
	const manager_func	managers[9] = {manage_cmd, manage_pipe, manage_or,
			manage_and, manage_infile, manage_outfile, manage_here_doc,
			manage_parenthesis, manage_append};

	tds = set_redirection(tds, data);
	if (g_status_signal != 0)
	{
		tds->code_exit = 130;
		return (1);
	}
	if (tds->left_root == NULL && is_redirection(tds->cat) == true)
		return (0);
	if(is_redirection(tds->cat) == true)
		tds = tds->left_root;
	if (tds->cat == IS_OR || tds->cat == IS_AND || tds->cat == IS_PIPE)
		data->is_op = true;
	managers[tds->cat](tds, data);
	return (0);
}
