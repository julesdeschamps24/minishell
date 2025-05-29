#include "free.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include <readline/chardefs.h>
#include <readline/history.h>
#include <stdio.h>
#include <stdlib.h>

static bool	whitespace_only(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (ft_isspace(str[i]) == 0)
			return (true);
		i++;
	}
	return (false);
}

int	handle_command(char *input, t_data *data)
{
	if (whitespace_only(input) == false)
		return (0);
	if (central_parsing(input, data, 0) == 0)
	{
		if (data->tds != NULL)
		{
			tds_exec(data->tds, data);
			data->exit_code = data->tds->code_exit;
			//ft_wait_pid(data->tds, data);
			// print_tds(data->tds);
			free_tds(data->tds);
		}
	}
	add_history(input);
	free(input);
	return (0);
}
