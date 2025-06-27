/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   manage_built_in.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:42:56 by adrouin           #+#    #+#             */
/*   Updated: 2025/06/27 12:22:04 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "free.h"
#include "minishell.h"
#include <stdlib.h>
#include <unistd.h>

void	wait_last_process(t_tds *tds, t_data *data)
{
	t_tds	*tmp;

	if (tds->first_pipe == false)
	{
		tmp = find_last_pipe(tds, data->tds, NULL);
		if (tds != tmp->left_root)
			waitpid(tmp->left_root->pid_child, NULL, 0);
	}
}

bool	is_built_in(t_tds *tds, t_data *data)
{
	int	i;

	i = 0;
	while (data->built_in_name[i])
	{
		if (ft_strcmp(tds->cmd, data->built_in_name[i]) == 0)
			return (true);
		i++;
	}
	return (false);
}

void	manage_built_in(t_tds *tds, t_data *data)
{
	if (tds->fd_w != -2)
		close(STDIN_FILENO);
	if (ft_strcmp(tds->arg[0], "cd") == 0)
		cd_cmd(data, tds);
	else if (ft_strcmp(tds->arg[0], "echo") == 0)
		echo_cmd(tds);
	else if (ft_strcmp(tds->arg[0], "env") == 0)
		env_cmd(tds, data);
	else if (ft_strcmp(tds->arg[0], "exit") == 0)
		exit_cmd(tds, data);
	else if (ft_strcmp(tds->arg[0], "export") == 0)
		export_cmd(tds, data);
	else if (ft_strcmp(tds->arg[0], "unset") == 0)
		unset_cmd(tds, data);
	else if (ft_strcmp(tds->arg[0], "pwd") == 0)
		pwd_cmd(data, tds);
}

void	built_in_with_pipe(t_data *data, t_tds *tds, char *path)
{
	int	code;

	free(path);
	if (g_status_signal == SIGPIPE)
	{
		free_tds(tds);
		free_data(data);
		exit(13);
	}
	manage_built_in(tds, data);
	code = tds->code_exit;
	free_tds(data->tds);
	free_data(data);
	exit(code);
}
