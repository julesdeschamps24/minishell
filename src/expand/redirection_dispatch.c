#include "error.h"
#include "expand.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include "wildcards.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

int	redirection_dispatch(char *str, t_data *data, t_tds *tds)
{
	char *expand_str;

	if (tds->cat != IS_HEREDOC)
	{
		if (var_ambigous_checker(str, data, tds) == 1)
			return (-1);
	}
	if (tds->is_ambigous == false)
	{
		expand_str = fill_str(str, size_full_str(str, data), data, NORMAL);
		if (!expand_str)
			return (-1);
		if (wildcard_in(expand_str) == true && tds->cat != IS_HEREDOC)
		{
			remove_quotes(expand_str, NORMAL, 0, 0);
			expand_str = wildcard_monitor(expand_str, tds);
			if (expand_str == NULL)
				return (-1);
			free(expand_str);
			return (0);
		}
		remove_quotes(expand_str, NORMAL, 0, 0);
		free(tds->cmd);
		tds->cmd = expand_str;
	}
	return (0);
}
