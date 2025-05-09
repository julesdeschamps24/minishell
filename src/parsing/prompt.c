#include "minishell.h"
#include "tokenization.h"
#include <stdio.h>
#include <stdlib.h>

// put in exec when all open because of heredoc
bool is_in_cmd_root(t_cat cat)
{
	if(cat == IS_HEREDOC)
		return (true);
	if(cat == IS_INFILE)
		return (true);
	if(cat == IS_OUTFILE)
		return (true);
	if(cat == IS_APPEND)
		return (true);
	if(cat == IS_CMD)
		return (true);
	return false;
}

// cas de figure
// ambious redirect seul:
// <$A
//
// ambious redirect en fin de left_root_cmd:
// <$A >b >c >d >e >f
//
// ambious redirect dans serie de cmd
// <$A ls | pwd | >$A cat

void add_is_ambigous(t_tds *it, t_tds* head)
{
	printf("HEAD: %s | %d\n", head->cmd, head->cat);
	printf("IT: %s | %d\n", it->cmd, it->cat);
	if(it->left_root != NULL)
	{
		if(is_in_cmd_root(it->cat) == false)
			add_is_ambigous(it->left_root, it);
		else
			add_is_ambigous(it->left_root, head);
	}
	if(it->right_root != NULL)
	{
		if(is_in_cmd_root(it->cat) == false)
			add_is_ambigous(it->right_root, it);
		else
			add_is_ambigous(it->right_root, head);

	}
}

int ambious_manager(t_tds *tds)
{
	if(tds->left_root != NULL)
		add_is_ambigous(tds->left_root, tds);
	if(tds->right_root != NULL)
		add_is_ambigous(tds->right_root, tds);
	// if(is_in_cmd_root(cmd_head->left_root->cat) == true)
	// {
		// head = cmd_head;
		// printf("HEAD: %s\n", head->cmd);
	// }
	// if(is_in_cmd_root(cmd_head->cat) == true)
	// {
		// remove_ambigous(tds->left_root, head);
		// printf("if\n");
	// }
	// else
	// {
		// remove_ambigous(tds->left_root, head);
		// printf("else\n");
	// }
	// if(tds->is_ambigous == true)
	// {
		// printf("%s\n", head->left_root->cmd);
		// head->left_root->is_ambigous = true;
	// }
	

// }
// if(tds->is_ambigous == true)
// {
	// free_tds(tds);
	// return (1);
// }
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
				// if(expand_monitoring(data->tds, data) == 0)
				// {
					// if(ambious_manager(data->tds) == 1)
						// data->tds = NULL;
					// if(data->tds != NULL)
					// {
						// tds_exec(data->tds, data);
						// ft_wait_pid(data->tds, data);
						print_tds(data->tds);
						free_tds(data->tds);
					// }
				// }
			}
			add_history(prompt);
		// if(data->tds != NULL)
			free(prompt);
		}
	}
	free_data(data);
	return (0);
}
