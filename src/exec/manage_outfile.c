/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   manage_outfile.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:43:13 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:55:31 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static	bool	forward_info(t_tds *tds)
{
	if (tds->is_in_infile == true)
	{
		tds->left_root->fd_r = tds->fd_r;
		tds->left_root->is_in_infile = true;
		if (tds->infile)
		{
			tds->left_root->infile = ft_strdup(tds->infile);
			if (tds->left_root->infile == NULL)
				return (false);
		}
	}
	if (tds->left_root->is_here_doc)
		tds->left_root->is_here_doc = tds->is_here_doc;
	return (true);
}

static	bool	create_fake_outfile(t_data *data, t_tds *tds)
{
	char	*file;
	int		fd;

	file = ft_strjoin(data->pwd, tds->cmd);
	if (!file)
		return (false);
	fd = open(file, O_WRONLY | O_CREAT, S_IRUSR | S_IWUSR);
	if (fd == -1)
		return (false);
	close(fd);
	tds->left_root->outfile = ft_strdup(tds->outfile);
	if (tds->left_root->outfile == NULL)
		return (false);
	return (true);
}

// Est-ce que c'est pas tds->code_exit = -1 si on ne peut pas open ? comme dans les infiles 

static	void	outfile_no_cmd(t_tds *tds, t_data *data)
{
	int		fd;
	char	max_path[PATH_MAX];
	char	*path;

	// if (tds->left_root && data->is_op == false)
		// tds_exec(tds->left_root, data);
	// else
	// {
		if (getcwd(max_path, PATH_MAX) == NULL)
		{
			tds->code_exit = -1;
			return ;
		}
		path = ft_strjoin(max_path, "/");
		path = ft_strjoin(path, tds->cmd);
		fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
		if (fd == -1)
		{
			tds->code_exit = 0;
			return ;
		}
		tds->code_exit = 0;
		close(fd);
		return ;
	// }
	if (getcwd(max_path, PATH_MAX) == NULL)
	{
		tds->code_exit = -1;
		return ;
	}
	path = ft_strjoin(max_path, "/");
	path = ft_strjoin(path, tds->cmd);
	fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd == -1)
	{
		tds->code_exit = 1;
		return ;
	}
	tds->code_exit = 0;
	close(fd);
	return ;
}

static	bool	update_redir_outfile(t_tds *tds, t_data *data)
{
	tds->left_root->is_near_pipe = tds->is_near_pipe;
	if (tds->is_in_outfile == false)
	{
		tds->left_root->outfile = ft_strdup(tds->cmd);
		if (tds->left_root->outfile == NULL)
			return (false);
	}
	else
	{
		if (create_fake_outfile(data, tds) == false)
			return (false);
	}
	tds->left_root->is_in_outfile = true;
	if (forward_info(tds) == false)
		return (false);
	return (true);
}

void	manage_outfile(t_tds *tds, t_data *data)
{
	if (expand_monitoring(tds, data) == 1)
		return ;
	if (is_no_cmd(tds) == true)
	{
		outfile_no_cmd(tds, data);
		return ;
	}
	if (update_redir_outfile(tds, data) == true)
	{
		// tds_exec(tds->left_root, data);
		if (tds->is_near_pipe == false)
			tds->code_exit = tds->left_root->code_exit;
	}
	else
		tds->code_exit = -1;
}
