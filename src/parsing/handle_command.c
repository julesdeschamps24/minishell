#include "minishell.h"
#include "tokenization.h"
#include <readline/history.h>
#include <stdio.h>
#include <stdlib.h>

int handle_command(char *prompt, t_data *data)
{
	if (central_parsing(prompt, data, 0) == 0)
	{
			if (data->tds != NULL)
			{
				tds_exec(data->tds, data);
				ft_wait_pid(data->tds, data);
				// print_tds(data->tds);
				free_tds(data->tds);
		}
	}
	add_history(prompt);
	free(prompt);
	return (0);
}
