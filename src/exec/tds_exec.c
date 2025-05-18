#include "libft.h"
#include "minishell.h"
#include <stdio.h>
#include <stdlib.h>

void manage_parenthesis(t_tds *tds, t_data *data)
{
	char *tmp;

	tmp = ft_strdup(tds->cmd);
	if(!tmp)
		return;
	subshell(tmp, data, tds);
	free(tmp);
}

int	tds_exec(t_tds *tds, t_data *data)
{
	const manager_func	managers[8] = {manage_cmd, manage_pipe, manage_or,
		manage_and, manage_infile, manage_outfile, manage_here_doc, manage_parenthesis};
	
	if(tds->cat == IS_OR || tds->cat == IS_AND || tds->cat == IS_PIPE)
		data->is_op = true;
	managers[tds->cat](tds, data);
	return (0);
}
