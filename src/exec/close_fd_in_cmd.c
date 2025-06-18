/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   close_fd_in_cmd.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/18 03:42:54 by judescha          #+#    #+#             */
/*   Updated: 2025/06/18 03:42:54 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "error.h"
#include "free.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static t_tds	*find_last_pipe(t_tds *tds, t_tds *head, t_tds *last_pipe)
{
	t_tds	*res;
	t_tds	*ret;

	if (!head)
		return (NULL);
	if (head->cat == IS_PIPE)
		last_pipe = head;
	if (head == tds)
	{
		ret = last_pipe;
		last_pipe = NULL;
		return (ret);
	}
	res = find_last_pipe(tds, head->right_root, last_pipe);
	if (res)
		return (res);
	res = find_last_pipe(tds, head->left_root, last_pipe);
	if (res)
		return (res);
	return (NULL);
}

void	close_fd(t_tds *start, t_tds *last)
{
	if (start != last)
	{
		if (start->left_root)
			close_fd(start->left_root, last);
		if (start->right_root)
			close_fd(start->right_root, last);
		if (start->fd_r != -2)
		{
			close(start->fd_r);
			start->fd_r = -2;
		}
		if (start->fd_w != -2)
		{
			close(start->fd_w);
			start->fd_w = -2;
		}
	}
}

void	close_unused_fd(t_tds *tds, t_tds *head)
{
	t_tds	*last_pipe;

	last_pipe = find_last_pipe(tds, head, NULL);
	close_fd(head, last_pipe);
	if (tds->fd_to_close != -2)
		close(tds->fd_to_close);
	tds->fd_to_close = -2;
	if (tds->last_fd != -2)
		close(tds->last_fd);
	tds->last_fd = -2;
}

void	close_process(t_tds *tds, char *path)
{
	if (tds->is_here_doc == true)
		unlink(tds->infile);
	if (tds->outfile)
		free(tds->outfile);
	if (tds->infile)
		free(tds->infile);
	if (tds->fd_r != -2)
		close(tds->fd_r);
	if (tds->fd_w != -2)
		close(tds->fd_w);
	if (path)
		free(path);
	tds->outfile = NULL;
	tds->infile = NULL;
	tds->fd_w = -2;
	tds->fd_r = -2;
}

void	print_error(char *ref, char *msg)
{
	char	*err_msg;
	int		size;

	if (ref == NULL)
		write(2, msg, sizeof(msg));
	else
	{
		size = ft_strlen(ref) + ft_strlen(msg);
		err_msg = calloc(sizeof(char), size + 1);
		ft_sprintf(err_msg, "%s%s", ref, msg);
		write(2, err_msg, size);
		free(err_msg);
	}
}
