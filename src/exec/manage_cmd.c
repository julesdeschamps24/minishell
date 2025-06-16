/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   manage_cmd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:42:58 by adrouin           #+#    #+#             */
/*   Updated: 2025/06/09 21:53:46 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "error.h"
#include "free.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static void	close_process(t_tds *tds, char *path)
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

t_tds	*find_last_pipe(t_tds *tds, t_tds *head, t_tds *last_pipe)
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

void close_fd(t_tds *start, t_tds *last)
{
	if(start != last)
	{
		if(start->left_root)
			close_fd(start->left_root, last);
		if(start->right_root)
			close_fd(start->right_root, last);
		if(start->fd_r != -2)
		{
			close(start->fd_r);
			start->fd_r = -2;
		}
		if(start->fd_w != -2)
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
	if(tds->last_fd != -2)
		close(tds->last_fd);
	tds->last_fd = -2;
}

static void	child_process(t_tds *tds, t_data *data)
{
	char	*path;

	clear_history();
	path = check_path(tds->arg[0], data);
	close_unused_fd(tds, data->tds);
	if (path == NULL && ft_strcmp("ls", tds->cmd) == 0)
	{
		ft_printf_err("OOOOOOOH im not a ls\n");
		close_process(tds, path);
		exit(0);
	}
	if (is_built_in(tds, data) == false && !path)
	{
		close_process(tds, path);
		print_error(tds->arg[0], NO_CMD);
		free_tds(data->tds);
		free_data(data);
		exit(127);
	}
	else
	{
		if (!change_fd(tds, data))
			exit(-1);
		if (is_built_in(tds, data) == true)
		{
			manage_built_in(tds, data);
			exit(tds->code_exit);
		}
		else
		{
			if (do_access(path, tds->arg[0]) == 1)
				execve(path, tds->arg, data->env);
			if (ft_strcmp("$PWD", tds->cmd) == 0)
			{
				close_process(tds, path);
				free_tds(data->tds);
				free_data(data);
				exit(126);
			}
			close_process(tds, path);
			print_error(tds->arg[0], NO_FILL);
			free_tds(data->tds);
			free_data(data);
			exit(127);
		}
	}
}

void handle_child_status(int status)
{
    if (WIFSIGNALED(status))
    {
        int sig = WTERMSIG(status);
        if (sig == SIGINT)
            write(1, "\n", 1);
        else if (sig == SIGQUIT)
            write(1, "Quit (core dumped)\n", 19);
    }
}

static void	do_fork_cmd(t_tds *tds, t_data *data)
{
	int	pid;
	int	status;

	pid = fork();
	if (pid == -1)
		exit(-1);
	tds->pid = pid;
	if (pid == 0)
		child_process(tds, data);
	if (tds->is_near_pipe == false)
	{
		pid = waitpid(-1, &status, 0);
		// handle_child_status(status);
		tds->code_exit = WEXITSTATUS(status);
		return ;
	}
	tds->pid_child = pid;
}

static void	built_in_no_fork(t_tds *tds, t_data *data)
{
	if (!change_fd(tds, data))
	{
		tds->code_exit = -1;
		return ;
	}
	manage_built_in(tds, data);
}


void	manage_cmd(t_tds *tds, t_data *data)
{
	if (tds->code_exit != 0)
		return ;
	if (expand_monitoring(tds, data) == 1)
	{
		tds->code_exit = 1;
		return ;
	}
	if (tds->is_ambigous == true)
		return ;
	if (is_built_in(tds, data) == true && tds->is_near_pipe == false)
		built_in_no_fork(tds, data);
	else
	{
		do_fork_cmd(tds, data);
		if (tds->is_here_doc == true)
			unlink(tds->infile);
		if (tds->outfile)
			free(tds->outfile);
		if (tds->infile)
			free(tds->infile);
	}
}
