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
#include <stdlib.h>

void	manage_parenthesis(t_tds *tds, t_data *data)
{
	char	*tmp;

	tmp = ft_strdup(tds->cmd);
	if (!tmp)
		return ;
	subshell(tmp, data, tds);
	free(tmp);
}

int	tds_exec(t_tds *tds, t_data *data)
{
	const manager_func	managers[9] = {manage_cmd, manage_pipe, manage_or,
			manage_and, manage_infile, manage_outfile, manage_here_doc,
			manage_parenthesis, manage_append};

	if (g_status_signal != 0)
	{
		tds->code_exit = 130;
		return (1);
	}
	if (tds->cat == IS_OR || tds->cat == IS_AND || tds->cat == IS_PIPE)
		data->is_op = true;
	managers[tds->cat](tds, data);
	return (0);
}
