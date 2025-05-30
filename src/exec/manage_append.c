/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   manage_append.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:42:53 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:42:54 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static	bool	create_append_outfile(t_data *data, t_tds *tds)
{
	char	*file;
	int		fd;

	file = ft_strjoin(data->pwd, tds->cmd);
	if (!file)
		return (false);
	fd = open(file, O_WRONLY | O_CREAT | O_APPEND, 0600);
	if (fd == -1)
	{
		free(file);
		return (false);
	}
	close(fd);
	tds->left_root->outfile = ft_strdup(tds->outfile);
	if (tds->left_root->outfile == NULL)
	{
		free(file);
		return (false);
	}
	free(file);
	return (true);
}

static	bool	update_redir_append(t_tds *tds, t_data *data)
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
		if (create_append_outfile(data, tds) == false)
			return (false);
	}
	tds->left_root->is_in_outfile = true;
	if (forward_info(tds) == false)
		return (false);
	return (true);
}

void	manage_append(t_tds *tds, t_data *data)
{
	int	pid;
	int	status;

	if (update_redir_append(tds, data) == true)
	{
		tds_exec(tds->left_root, data);
		if (tds->is_near_pipe == true)
			tds->code_exit = tds->left_root->code_exit;
		else
		{
			pid = waitpid(-1, &status, 0);
			WEXITSTATUS(status);
			tds->code_exit = status;
		}
	}
	else
		tds->code_exit = -1;
}
