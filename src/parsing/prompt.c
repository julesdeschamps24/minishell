#include "minishell.h"

int	prompt_display(t_data *data)
{
	char *prompt;

	while(1)
	{
		// usleep(8000);
		prompt = readline("[minishell] > ");
		if(!prompt)
			break;
		parsing(prompt, data);
		// debug(data->tds, data);
		tds_exec(data->tds, data);
		ft_wait_pid(data->tds, data);
		add_history(prompt);
		free(prompt);
	}
	return (0);
}
