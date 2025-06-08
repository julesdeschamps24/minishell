#include "libft.h"
#include "minishell.h"
#include <stdio.h>
#include <stdlib.h>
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

static t_tds	*last_tds_node(t_tds *tds)
{
	t_tds	*tmp;

	tmp = tds;
	while (tmp && is_redirection(tmp->cat) == true)
	{
		tmp = tmp->left_root;
		if (tmp != NULL && is_redirection(tmp->cat) == true)
			tds = tds->left_root;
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

// static t_tds 	*fix_good_order(t_tds *tds, t_tds *last, t_data *data, int redir_count)
// {}

static t_tds *redirection_error(t_tds *tds, t_tds *start)
{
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
		last->left_root->outfile = tds->outfile;
		last->left_root->fd_w = tds->fd_w;
	}
}

t_tds	*set_redirection(t_tds *tds, t_data *data)
{
	int					redir_count;
	t_tds				*start;
	t_tds				*last;
	const manager_func	managers[9] = {manage_cmd, manage_pipe, manage_or,
			manage_and, manage_infile, manage_outfile, manage_here_doc,
			manage_parenthesis, manage_append};

	start = tds;
	last = last_tds_node(tds);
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
		if (redir_count == 0)
		{
			if (last->left_root)
			{
				last->left_root->infile = tds->infile;
				last->left_root->fd_r = tds->fd_r;
				if (last->cat == IS_HEREDOC)
					last->left_root->is_here_doc = true;
			}
			else if (tds->cat == IS_HEREDOC)
			{
				unlink(tds->infile);
				free(tds->infile);
			}
			tds = last;
			break ;
		}
		if (tds->cat == IS_HEREDOC)
		{
			close(tds->fd_r);
			unlink(tds->infile);
			free(tds->infile);
		}
		tds = start;
	}
	return (tds);
}
