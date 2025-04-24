#include "minishell.h"

int	prompt_display(t_data *data)
{
	char *prompt;

	while(1)
	{
		usleep(8000);
		prompt = readline("[minishell] > ");
		if(!prompt)
			break;
		parsing(prompt, data);
		debug(data->tds, data);
		tds_exec(data->tds, data);
		add_history(prompt);
		free(prompt);
	}
	// see history
	// HIST_ENTRY **list = history_list();
	// for (int i = 0; list[i] != NULL; i++)
	// {
		// printf("history = %s\n", list[i]->line);
	// }
	// rl_clear_history();
	return (0);
}
