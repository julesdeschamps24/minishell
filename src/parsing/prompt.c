#include "minishell.h"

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
			parsing(prompt, data);
			tds_exec(data->tds, data);
			ft_wait_pid(data->tds, data);
			add_history(prompt);
			free(prompt);
		}
	}
	return (0);
}
