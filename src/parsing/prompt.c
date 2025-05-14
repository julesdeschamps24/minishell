#include "minishell.h"
#include "tokenization.h"
#include <stdio.h>
#include <stdlib.h>

// put in exec when all open because of heredoc

int	prompt_display(t_data *data)
{
	char	*prompt;

	while (1)
	{
		prompt = readline("[minishell] > ");
		if (!prompt || prompt == NULL)
		{
			if (prompt == NULL)
				printf("exit\n");
			break ;
		}
		if (ft_strcmp(prompt, ""))
		{
			if (central_parsing(prompt, data, 0) == 0)
			{
				if (expand_monitoring(data->tds, data) == 0)
				{
					// if (ambigous_manager(data->tds) == 1)
						// data->tds = NULL;
					// if (data->tds != NULL)
					// {
						// tds_exec(data->tds, data);
						// ft_wait_pid(data->tds, data);
						print_tds(data->tds);
						free_tds(data->tds);
					// }
				}
			}
			add_history(prompt);
			free(prompt);
		}
	}
	free_data(data);
	return (0);
}
