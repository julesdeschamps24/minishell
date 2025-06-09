/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   update_fd.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:43:31 by adrouin           #+#    #+#             */
/*   Updated: 2025/06/06 18:35:32 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "minishell.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static int	change_inf_out(t_tds *tds, t_data *data)
{
	char *tmp;

	if (tds->infile)
	{
		tmp = ft_strdup(tds->infile);
		free(tds->infile);
		tds->infile = ft_strjoin(data->pwd, tmp);
		free(tmp);
		tds->fd_r = open(tds->infile, O_RDONLY | S_IRUSR | S_IWUSR);
		if (tds->fd_r == -1)
		{
			perror(tds->infile);
			return (false);
		}
	}
	if (tds->outfile)
	{
		tmp = ft_strdup(tds->outfile);
		free(tds->outfile);
		tds->outfile = ft_strjoin(data->pwd, tmp);
		free(tmp);
		if(tds->is_append == true)
			tds->fd_w = open(tds->outfile, O_WRONLY | O_CREAT | O_APPEND, 0644);
		else
			tds->fd_w = open(tds->outfile, O_WRONLY | O_CREAT, S_IRUSR | S_IWUSR);
		if (tds->fd_w == -1)
		{
			perror(tds->outfile);
			return (false);
		}
	}
	return (true);
}

bool	change_fd(t_tds *tds, t_data *data)
{
	if (change_inf_out(tds, data) == false)
		return (false);
	if (tds->fd_r != -2)
	{
		dup2(tds->fd_r, STDIN_FILENO);
		// printf("processus fils: fd_1: close: %d\n", tds->fd_r);
		close(tds->fd_r);
		if (tds->is_here_doc == true)
			unlink(tds->infile);
		free(tds->infile);
		tds->infile = NULL;
	}
	if (tds->fd_w != -2)
	{
		dup2(tds->fd_w, STDOUT_FILENO);
		// printf("processus fils: fd_2: close: %d\n", tds->fd_w);
		close(tds->fd_w);
		free(tds->outfile);
		tds->outfile = NULL;
	}
	if (tds->fd_to_close != -2)
	{
		close(tds->fd_to_close);
		// printf("processus fils: to close: close: %d\n", tds->fd_to_close);
	}
	return (true);
}
