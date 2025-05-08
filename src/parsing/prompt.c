#include "minishell.h"
#include <stdio.h>
#include <stdlib.h>

int remove_ambigous(t_tds *head)
{
	if(head->left_root != NULL)
	{
		if(head->left_root->is_ambigous == true)
		{
			free_tds(head->left_root);
			head->left_root = NULL;
		}
		else
			remove_ambigous(head->left_root);
	}
	if(head->right_root)
	{
		if(head->right_root->is_ambigous == true)
		{
			free_tds(head->right_root);
			head->right_root = NULL;
		}
		else
			remove_ambigous(head->right_root);
	}
	if(head->is_ambigous == true)
	{
		free_tds(head);
		return (1);
	}
	return (0);
}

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
				if(expand_monitoring(data->tds, data) == 0)
				{
					if(remove_ambigous(data->tds) == 1)
						data->tds = NULL;
					// tds_exec(data->tds, data);
					// ft_wait_pid(data->tds, data);
					if(data->tds != NULL)
					{
						print_tds(data->tds);
						free_tds(data->tds);
					}
				}
			}
			add_history(prompt);
		// if(data->tds != NULL)
			free(prompt);
		}
	}
	free_data(data);
	return (0);
}
