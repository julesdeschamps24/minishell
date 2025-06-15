/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tds_exec.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:43:27 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 17:37:33 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "minishell.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void	manage_parenthesis(t_tds *tds, t_data *data)
{
	char	*tmp;

	tmp = ft_strdup(tds->cmd);
	if (!tmp)
		return ;
	subshell(tmp, data, tds);
	free(tmp);
}

bool	is_redirection(t_cat cat)
{
	if (cat == IS_HEREDOC || cat == IS_INFILE || cat == IS_OUTFILE
		|| cat == IS_APPEND)
		return (true);
	return (false);
}

int	tds_exec(t_tds *tds, t_data *data)
{
	const t_manager_func	managers[9] = {manage_cmd, manage_pipe, manage_or,
			manage_and, manage_infile, manage_outfile, manage_here_doc,
			manage_parenthesis, manage_append};

	tds = set_redirection(tds, data);
	if (g_status_signal != 0)
	{
		tds->code_exit = 130;
		return (1);
	}
	if ((tds->left_root == NULL && is_redirection(tds->cat) == true)
		|| tds->code_exit != 0)
		return (0);
	if (is_redirection(tds->cat) == true)
		tds = tds->left_root;
	if (tds->cat == IS_OR || tds->cat == IS_AND || tds->cat == IS_PIPE)
		data->is_op = true;
	managers[tds->cat](tds, data);
	return (0);
}
