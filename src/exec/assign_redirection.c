#include "libft.h"
#include "minishell.h"
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static int	counter_for_redirection(t_tds *tds)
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

static t_tds	*last_tds_node(t_tds *tds, t_tds *start)
{
	t_tds	*tmp;

	tmp = tds;
	while (tmp && is_redirection(tmp->cat) == true)
	{
		tmp = tmp->left_root;
		if (tmp != NULL && is_redirection(tmp->cat) == true)
			tds = tds->left_root;
	}
	if (tds->left_root)
	{
		tds->left_root->fd_r = start->fd_r;
		tds->left_root->fd_w = start->fd_w;
		tds->left_root->fd_to_close = start->fd_to_close;
	}
	return (tds);
}

static t_tds	*update_tds_index(t_tds *tds, int *rc)
{
	int	i;

	i = 0;
	while (i < ((*rc) - 1))
	{
		tds = tds->left_root;
		i++;
	}
	(*rc)--;
	return (tds);
}

static t_tds	*redirection_error(t_tds *tds, t_tds *start)
{
	t_tds	*tmp;

	tmp = start;
	while (tmp)
	{
		if (tmp->infile)
			free(tmp->infile);
		if (tmp->outfile)
			free(tmp->outfile);
		tmp->infile = NULL;
		tmp->outfile = NULL;
		tmp = tmp->left_root;
	}
	start->code_exit = tds->code_exit;
	while (tds->left_root && tds->left_root->cat != IS_CMD
		&& is_redirection(tds->cat) == true)
		tds = tds->left_root;
	if (tds->left_root == NULL)
		return (tds);
	tds->code_exit = start->code_exit;
	return (tds);
}

void	update_outfile(t_tds *tds, t_tds *last)
{
	if (last->left_root)
	{
		if (last->left_root->outfile)
		{
			free(last->left_root->outfile);
			last->left_root->outfile = NULL;
		}
		if (last->left_root->fd_w != -2)
		{
			close(last->left_root->fd_w);
			last->left_root->fd_w = -2;
		}
		last->left_root->outfile = strdup(tds->cmd);
		if (tds->cat == IS_APPEND)
			tds->left_root->is_append = true;
		else
			tds->left_root->is_append = false;
	}
}

static bool	heredoc_last_infile(t_tds *tds, t_tds *start)
{
	while (start)
	{
		if ((start->cat == IS_INFILE || start->cat == IS_HEREDOC)
			&& tds != start)
			return (false);
		else if (start == tds)
			return (true);
		start = start->left_root;
	}
	return (false);
}

void	destroy_heredoc(t_tds *tds)
{
	close(tds->fd_r);
	unlink(tds->infile);
	free(tds->infile);
}

void	update_infile(t_tds *tds, t_tds *last, t_tds *start)
{
	if (last->left_root)
	{
		if (last->left_root->fd_r != -2)
		{
			close(last->left_root->fd_r);
			last->left_root->fd_r = -2;
		}
		if (last->left_root->infile)
		{
			free(last->left_root->infile);
			last->left_root->infile = NULL;
		}
		if (tds->cat == IS_INFILE)
			last->left_root->infile = strdup(tds->cmd);
		else if (heredoc_last_infile(tds, start) == true)
		{
			last->left_root->infile = tds->infile;
			last->left_root->is_here_doc = true;
		}
		else if (tds->cat == IS_HEREDOC)
			destroy_heredoc(tds);
	}
	else if (tds->cat == IS_HEREDOC)
		destroy_heredoc(tds);
}

t_tds	*set_redirection(t_tds *tds, t_data *data)
{
	int						redir_count;
	t_tds					*start;
	t_tds					*last;
	const t_manager_func	managers[9] = {manage_cmd, manage_pipe, manage_or,
			manage_and, manage_infile, manage_outfile, manage_here_doc,
			manage_parenthesis, manage_append};

	start = tds;
	last = last_tds_node(tds, start);
	redir_count = counter_for_redirection(tds);
	while (redir_count > 0)
	{
		tds = update_tds_index(tds, &redir_count);
		managers[tds->cat](tds, data);
		if (g_status_signal != 0)
			return (tds);
		if (tds->code_exit != 0)
			return (redirection_error(tds, start));
		if (tds->cat == IS_OUTFILE || tds->cat == IS_APPEND)
			update_outfile(tds, last);
		if (tds->cat == IS_INFILE || tds->cat == IS_HEREDOC)
			update_infile(tds, last, start);
		tds = start;
	}
	return (last);
}
