#include "minishell.h"
#include <stdlib.h>

// void free_tds(t_tds *tds)
// {
	// t_tds *head;
	// t_tds *left_root;
	// t_tds *right_root;
// 
	// head = tds;
	// right_root = tds;
	// left_root = tds;
	// if(tds->left_root)
		// free_tds(tds->left_root)

int	prompt_display(t_data *data)
{
	char *prompt;

	while(1)
	{
		usleep(8000);
		prompt = readline("[minishell] > ");
		if(!prompt)
			break;
		if(parsing(prompt, data) == 0)
			tds_exec(data->tds, data);
		// if(data->tds != NULL)
			// free_tds(data->tds);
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
