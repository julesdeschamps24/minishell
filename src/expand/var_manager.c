#include "error.h"
#include "wildcards.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

int	manage_ambigous_error(t_tds *it, t_tds *head, char *err_str)
{
	if (it->left_root != NULL)
	{
		if (is_in_cmd_root(head->cat) == false)
			manage_ambigous_error(it->left_root, it, err_str);
		else
			manage_ambigous_error(it->left_root, head, err_str);
	}
	if (it->left_root == NULL && it->already_print != true)
	{
		it->is_ambigous = true;
		ft_printf_err("%s : %s", err_str, AMBIGOUS_REDIR);
	}
	it->already_print = true;
	return (0);
}

int	convert_dollar_to_env(char **str, t_data *data, t_cat cat, t_tds *tds)
{
	int		size_need;
	char	*expand_str;
	int		result;

	size_need = size_full_str((*str), data);
	if (cat == IS_INFILE || cat == IS_OUTFILE || cat == IS_APPEND)
	{
		result = ambious_redir_check((*str), data);
		if (result == 1)
			return (1);
		if (result == 2 && tds->already_print == false)
			return (manage_ambigous_error(tds, data->tds, (*str)));
	}
	expand_str = full_str_with_quotes((*str), size_need, data, NORMAL);
	if (!expand_str)
		return (1);
	if(wildcard_in(expand_str) == true && cat != IS_HEREDOC)
	{
		printf("fdsffa\n");
		expand_str = wildcard_monitor(expand_str, tds);
		// return (0);
	}
	remove_quotes(expand_str, NORMAL, 0, 0);
	free(*str);
	(*str) = expand_str;
	return (0);
}

int	redirection_for_expand(t_tds *head, t_data *data)
{
	int	i;

	i = 0;
	if (head->cat != IS_CMD && head->cat != IS_HEREDOC)
	{
		if (convert_dollar_to_env(&head->cmd, data, head->cat, head) == 1)
			return (1);
	}
	else if (head->cat == IS_CMD)
	{
		while (head->arg[i])
		{
			if (convert_dollar_to_env(&head->arg[i], data, head->cat, head) == 1
				|| convert_dollar_to_env(&head->cmd, data, head->cat,
					head) == 1)
				return (1);
			i++;
		}
	}
	else
		remove_quotes(head->cmd, NORMAL, 0, 0);
	return (0);
}

int	expand_monitoring(t_tds *head, t_data *data)
{
	if (head->left_root != NULL)
	{
		if (expand_monitoring(head->left_root, data) == 1)
			return (1);
	}
	if (head->right_root != NULL)
	{
		if (expand_monitoring(head->right_root, data) == 1)
			return (1);
	}
	if (head->cat != IS_OR && head->cat != IS_AND && head->cat != IS_PIPE)
	{
		additional_tds_data(head);
		if (redirection_for_expand(head, data) == 1)
			return (1);
	}
	return (0);
}
