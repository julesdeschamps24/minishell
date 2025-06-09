/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   manage_cmd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:42:58 by adrouin           #+#    #+#             */
/*   Updated: 2025/06/06 18:46:33 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "free.h"
#include "libft.h"
#include "minishell.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static void	child_process(t_tds *tds, t_data *data)
{
	char	*path;

	clear_history();
	path = check_path(tds->arg[0], data);
	if (path == NULL && ft_strcmp("ls", tds->cmd) == 0)
	{
		ft_printf_err("OOOOOOOH im not a ls\n");
		exit(0);
	}
	if (is_built_in(tds, data) == false && !path)
	{
		if (tds->is_here_doc == true)
		{
			unlink(tds->infile);
			free(tds->infile);
		}
		if (tds->outfile)
			free(tds->outfile);
		if (tds->infile)
			free(tds->infile);
		ft_printf_err("%s: command not found\n", tds->arg[0]);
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
			if(path)
				free(path);
			manage_built_in(tds, data);
			exit(tds->code_exit);
		}
		else
		{
			if (do_access(path, tds->arg[0]) == 1)
				execve(path, tds->arg, data->env);
			if (ft_strcmp("$PWD", tds->cmd) == 0)
			{
				if (tds->is_here_doc == true)
				{
					unlink(tds->infile);
					free(tds->infile);
				}
				if (tds->outfile)
					free(tds->outfile);
				if (tds->infile)
					free(tds->infile);
				if(path)
					free(path);
				free_tds(data->tds);
				free_data(data);
				exit(126);
			}
			if (tds->is_here_doc == true)
			{
				unlink(tds->infile);
				free(tds->infile);
			}
			if (tds->outfile)
				free(tds->outfile);
			if (tds->infile)
				free(tds->infile);
			ft_printf_err("%s: No such file or directory\n", tds->arg[0]);
			if(path)
				free(path);
			free_tds(data->tds);
			free_data(data);
			exit(127);
		}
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
	if(tds->is_ambigous == true)
		return;
	if (is_built_in(tds, data) == true && tds->is_near_pipe == false)
		built_in_no_fork(tds, data);
	else
	{
		do_fork_cmd(tds, data);
		if (tds->is_here_doc == true)
		{
			unlink(tds->infile);
			free(tds->infile);
			tds->infile = NULL;
		}
		if (tds->outfile)
			free(tds->outfile);
		if (tds->infile)
			free(tds->infile);
	}
}
