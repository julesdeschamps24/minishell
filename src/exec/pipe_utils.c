/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipe_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 03:20:34 by judescha          #+#    #+#             */
/*   Updated: 2025/06/26 03:21:33 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

void	update_following_pipe(t_tds *tds)
{
	if (tds->first_pipe == true)
		tds->left_root->first_pipe = false;
	else
		tds->left_root->first_pipe = false;
	tds->right_root->first_pipe = false;
}

void	check_return_status(t_tds *tds, int status)
{
	int	code;

	code = WEXITSTATUS(status);
	if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
	{
		write(1, "\n", 1);
		tds->code_exit = 130;
	}
	else if (WIFSIGNALED(status) && WTERMSIG(status) == SIGQUIT)
	{
		write(1, "Quit\n", 5);
		tds->code_exit = 131;
	}
	else
		tds->code_exit = code;
}

int	wait_child(t_tds *tds)
{
	int	status;

	status = -9;
	if (tds->left_root)
		wait_child(tds->left_root);
	if (tds->right_root)
		wait_child(tds->right_root);
	if (tds->pid_child != 0 || tds->pid != 0)
	{
		waitpid(tds->pid_child, &status, 0);
		if (status != -9)
			check_return_status(tds, status);
	}
	return (0);
}
