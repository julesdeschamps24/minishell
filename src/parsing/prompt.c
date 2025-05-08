#include "minishell.h"
#include <stdio.h>
#include <stdlib.h>

int	prompt_display(t_data *data)
{
	char *prompt;

	while(1)
	{
		prompt = readline("[minishell] > ");
		if(!prompt || prompt == NULL)
		{
			if(prompt == NULL)
				printf("exit\n");
			break;
		}
		if(ft_strcmp(prompt, ""))
		{
			if(central_parsing(prompt, data, 0) == 0)
			{
				printf("%d\n", data->tds->cat);
				// if(manage_env_expend(data->tds, data) == 0)
					print_tds(data->tds);
					// tds_exec(data->tds, data);
			// ft_wait_pid(data->tds, data);
			free_tds(data->tds);
			}
			add_history(prompt);
		// if(data->tds != NULL)
			free(prompt);
		}
	}
	free_data(data);
	return (0);
}
