#include "minishell.h"
#include <stdio.h>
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
		prompt = readline("[minishell] > ");
		if(!prompt || prompt == NULL)
		{
			if(prompt == NULL)
				printf("exit\n");
			break;
		}
		if(ft_strcmp(prompt, ""))
		{
			if(parsing(prompt, data) == 0)
			{
				printf("%d\n", data->tds->cat);
				if(manage_env_expend(data->tds, data) == 0)
					print_tds(data->tds);
					// tds_exec(data->tds, data);
			}
			// ft_wait_pid(data->tds, data);
			add_history(prompt);
		// if(data->tds != NULL)
			// free_tds(data->tds);
			free(prompt);
		}
	}
	return (0);
}
