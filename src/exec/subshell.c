/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   subshell.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:43:24 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:54:05 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "free.h"
#include "minishell.h"
#include <readline/history.h>
#include <sys/wait.h>

static t_data	*init_subshell_data(char **env)
{
	t_data	*data;

	data = ft_calloc(sizeof(t_data), 1);
	if (!data)
		return (0);
	if (init_data(data, env) == 1)
		return (NULL);
	signal_init();
	return (data);
}

static int	child_process(char *str, t_data *data)
{
	int		exit_code;
	t_data	*isolated;

	isolated = init_subshell_data(data->env);
	if (!isolated)
		return (1);
	free_tds(data->tds);
	if (handle_command(str, isolated) == 1)
		return (1);
	exit_code = isolated->exit_code;
	clear_history();
	free_data(isolated);
	free_data(data);
	exit(exit_code);
}

int	subshell(char *str, t_data *data, t_tds *tds)
{
	pid_t	pid;
	int		status;
	int		error;

	pid = fork();
	if (pid == -1)
		return (1);
	if (pid == 0)
	{
		error = child_process(str, data);
		if (error != 0)
			return (error);
	}
	waitpid(-1, &status, 0);
	status = status >> 8;
	tds->code_exit = status;
	return (0);
}
