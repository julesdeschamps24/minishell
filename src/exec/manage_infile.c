/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   manage_infile.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:43:00 by adrouin           #+#    #+#             */
/*   Updated: 2025/06/06 18:50:50 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "minishell.h"
#include "error.h"
#include "free.h"
#include "expand.h"

bool	is_no_cmd(t_tds *tds)
{
	t_tds	*temp;
	int		i;

	i = 0;
	temp = tds;
	while (temp)
	{
		if (temp->cat == IS_CMD)
			return (false);
		temp = temp->left_root;
		i++;
	}
	return (true);
}

static	bool	forward_info_infile(t_tds *tds)
{
	if (tds->is_in_outfile == true || tds->is_near_pipe == true)
	{
		tds->left_root->fd_w = tds->fd_w;
		tds->left_root->is_in_outfile = true;
		if (tds->outfile)
		{
			tds->left_root->outfile = ft_strdup(tds->outfile);
			if (tds->left_root->outfile == NULL)
				return (false);
		}
	}
	if (tds->left_root->is_here_doc)
		tds->left_root->is_here_doc = tds->is_here_doc;
	return (true);
}

static	bool	create_fake_infile(t_data *data, t_tds *tds)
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
	tds->left_root->infile = ft_strdup(tds->infile);
	if (tds->left_root->infile == NULL)
		return (false);
	return (true);
}

static	bool	update_redir_infile(t_tds *tds, t_data *data)
{
	tds->left_root->is_near_pipe = tds->is_near_pipe;
	if (tds->is_in_infile == false)
	{
		tds->left_root->infile = ft_strdup(tds->cmd);
		if (tds->left_root->infile == NULL)
			return (false);
	}
	else
	{
		if (create_fake_infile(data, tds) == false)
			return (false);
	}
	tds->left_root->is_in_infile = true;
	if (forward_info_infile(tds) == false)
		return (false);
	return (true);
}

static	void	infile_no_cmd(t_tds *tds, t_data *data)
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
		fd = open(path, O_RDONLY);
		if (fd == -1)
		{
			ft_printf_err("%s : No such file or directory\n");
			tds->code_exit = 1;
			return ;
		}
		close(fd);
		tds->code_exit = 0;
		return ;
	// }
}

void	manage_infile(t_tds *tds, t_data *data)
{
	if (expand_monitoring(tds, data) == 1)
		return ;
	if (is_no_cmd(tds) == true)
	{
		infile_no_cmd(tds, data);
		return ;
	}
	if (update_redir_infile(tds, data) == true)
	{
		// tds_exec(tds->left_root, data);
		if (tds->is_near_pipe == false)
			tds->code_exit = tds->left_root->code_exit;
	}
	else
		tds->code_exit = -1;
}
