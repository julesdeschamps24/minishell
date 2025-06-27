/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   manage_cmd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/18 03:43:06 by judescha          #+#    #+#             */
/*   Updated: 2025/06/27 16:30:51 by adrouin          ###   ########.fr       */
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
#include <sys/wait.h>
#include <unistd.h>

static void	manage_real_cmd(t_tds *tds, t_data *data, char *path)
{
	if (!change_fd(tds))
	{
		free(path);
		free_data(data);
		exit(1);
	}
	if (is_built_in(tds, data) == true)
		built_in_with_pipe(data, tds, path);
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

static void	wait_last_process(t_tds *tds, t_data *data)
{
	t_tds	*tmp;

	if (tds->first_pipe == false)
	{
		tmp = find_last_pipe(tds, data->tds, NULL);
		if (tds != tmp->left_root)
			waitpid(tmp->left_root->pid_child, NULL, 0);
	}
}

static void	child_process(t_tds *tds, t_data *data)
{
	char	*path;

	clear_history();
	reset_signals_child();
	path = check_path(tds->arg[0], data);
	close_unused_fd(tds, data->tds);
	if (is_built_in(tds, data) == false && !path)
	{
		wait_last_process(tds, data);
		dup2(tds->fd_r, STDIN_FILENO);
		close_process(tds, path);
		print_error(tds->arg[0], NO_CMD);
		free_tds(data->tds);
		free_data(data);
		exit(127);
	}
	else
		manage_real_cmd(tds, data, path);
}

static void	do_fork_cmd(t_tds *tds, t_data *data)
{
	int	pid;

	pid = fork();
	if (pid == -1)
		exit(-1);
	if (pid == 0)
		child_process(tds, data);
	parent_sigint_control();
	tds->pid_child = pid;
}

static void	built_in_no_fork(t_tds *tds, t_data *data)
{
	int	original_stdin;
	int	original_stdout;

	original_stdin = dup(STDIN_FILENO);
	original_stdout = dup(STDOUT_FILENO);
	if (!change_fd(tds))
	{
		dup2(original_stdin, STDIN_FILENO);
		dup2(original_stdout, STDOUT_FILENO);
		close(original_stdin);
		close(original_stdout);
		tds->code_exit = 1;
		return ;
	}
	exit_close(tds, original_stdin, original_stdout);
	manage_built_in(tds, data);
	if (is_built_in(tds, data) == true && tds->is_near_pipe == false)
	{
		dup2(original_stdin, STDIN_FILENO);
		dup2(original_stdout, STDOUT_FILENO);
		close(original_stdin);
		close(original_stdout);
	}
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
		if (tds->outfile)
			free(tds->outfile);
		if (tds->infile)
			free(tds->infile);
	}
}
