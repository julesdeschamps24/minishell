/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:41:19 by adrouin           #+#    #+#             */
/*   Updated: 2025/06/27 17:08:25 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "built_in.h"
#include "free.h"
#include "libft.h"
#include "minishell.h"
#include <readline/history.h>
#include <stdio.h>

static void	too_many_args(char **args, int *error, t_tds *tds)
{
	int	err;

	err = 0;
	if (check_value(args[1], &err, 0) == -257 || err != 0)
	{
		ft_printf_err("exit: %s : numeric argument required\n", args[1]);
		tds->code_exit = 2;
		return ;
	}
	tds->code_exit = 1;
	ft_printf_err("exit: too many arguments\n");
	(*error) = -1;
	return ;
}

static void	one_arg(t_tds *tds, char *str)
{
	int	err;

	err = 0;
	tds->code_exit = check_value(str, &err, 0);
	if (tds->code_exit < 0 && tds->code_exit > -256)
		tds->code_exit = 256 + tds->code_exit;
	if (err != 0 || tds->code_exit < 0 || tds->code_exit > 255)
	{
		ft_printf_err("exit: %s : numeric argument required\n", str);
		tds->code_exit = 2;
	}
	else if (tds->first_pipe == true)
		ft_printf_err("exit\n");
}

void	close_exit(t_tds *tds, t_data *data)
{
	if (tds->fd_r != -2)
		close(tds->fd_r);
	if (tds->fd_w != -2)
		close(tds->fd_w);
	if (tds->fd_to_close != -2)
		close(tds->fd_to_close);
	if (tds->last_fd != -2)
		close(tds->last_fd);
	free_tds(data->tds);
	free_data(data);
	clear_history();
}

bool	exit_cmd(t_tds *tds, t_data *data)
{
	int	nb_args;
	int	error;

	error = 0;
	nb_args = ft_strvlen(tds->arg);
	if (nb_args == 1 && tds->first_pipe == true)
	{
		tds->code_exit = data->exit_code;
		ft_printf_err("exit\n");
	}
	else if (nb_args == 2)
		one_arg(tds, tds->arg[1]);
	else if (nb_args > 2)
	{
		too_many_args(tds->arg, &error, tds);
		if (tds->code_exit == 1 && error != -1)
			return (true);
	}
	if (error == -1)
		return (false);
	error = tds->code_exit;
	close_exit(tds, data);
	exit(error);
}
