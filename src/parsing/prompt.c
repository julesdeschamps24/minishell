#include "minishell.h"
#include "tokenization.h"
#include <stdio.h>
#include <stdlib.h>

// put in exec when all open because of heredoc
bool	is_in_cmd_root(t_cat cat)
{
	if (cat == IS_HEREDOC)
		return (true);
	if (cat == IS_INFILE)
		return (true);
	if (cat == IS_OUTFILE)
		return (true);
	if (cat == IS_APPEND)
		return (true);
	if (cat == IS_CMD)
		return (true);
	return (false);
}

void	add_is_ambigous(t_tds *it, t_tds *head)
{
	if (it->left_root != NULL)
	{
		if (is_in_cmd_root(head->cat) == false)
			add_is_ambigous(it->left_root, it);
		else
			add_is_ambigous(it->left_root, head);
	}
	if (it->right_root != NULL)
	{
		if (is_in_cmd_root(head->cat) == false)
			add_is_ambigous(it->right_root, it);
		else
			add_is_ambigous(it->right_root, head);
	}
	if ((head->cat == IS_APPEND || head->cat == IS_OUTFILE
			|| head->cat == IS_INFILE || head->cat == IS_HEREDOC)
		&& it->is_ambigous == true)
		head->is_ambigous = true;
}

void	free_ambigous(t_tds *head)
{
	if (head->left_root != NULL)
	{
		if (head->left_root->is_ambigous == true)
		{
			free_tds(head->left_root);
			head->left_root = NULL;
		}
		else
			free_ambigous(head->left_root);
	}
	if (head->right_root != NULL)
	{
		if (head->right_root->is_ambigous == true)
		{
			free_tds(head->right_root);
			head->right_root = NULL;
		}
		else
			free_ambigous(head->right_root);
	}
}

int	ambigous_manager(t_tds *tds)
{
	add_is_ambigous(tds, tds);
	if (tds->is_ambigous == true)
	{
		free_tds(tds);
		return (1);
	}
	free_ambigous(tds);
	return (0);
}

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
					if (ambigous_manager(data->tds) == 1)
						data->tds = NULL;
					if (data->tds != NULL)
					{
						// tds_exec(data->tds, data);
						// ft_wait_pid(data->tds, data);
						print_tds(data->tds);
						free_tds(data->tds);
					}
				}
			}
			add_history(prompt);
			free(prompt);
		}
	}
	free_data(data);
	return (0);
}
