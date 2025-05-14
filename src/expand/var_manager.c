#include "error.h"
#include "expand.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include "wildcards.h"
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

int	expand_dispatch(char **str, t_data *data, t_cat cat, t_tds *tds)
{
	char	*expand_str;
	int		result;

	if (cat == IS_INFILE || cat == IS_OUTFILE || cat == IS_APPEND)
	{
		result = ambigous_redir_check((*str), data);
		if (result == 1)
			return (1);
		if (result == 2 && tds->already_print == false)
			return (manage_ambigous_error(tds, data->tds, (*str)));
	}
	expand_str = fill_str((*str), size_full_str((*str), data), data, NORMAL);
	if (!expand_str)
		return (1);
	if (wildcard_in(expand_str) == true && cat != IS_HEREDOC)
	{
		expand_str = wildcard_monitor(expand_str, tds);
		if (expand_str == NULL)
			return (1);
		// ambigous_for_wildcards(tds, expand_str);
	}
	remove_quotes(expand_str, NORMAL, 0, 0);
	free(*str);
	(*str) = expand_str;
	return (0);
}

int	expand_dispatch_conditions(t_tds *head, t_data *data)
{
	int	i;
	int	tmp;

	i = 0;
	if (head->cat != IS_CMD && head->cat != IS_HEREDOC)
	{
		if (expand_dispatch(&head->cmd, data, head->cat, head) == -1)
			return (1);
	}
	else if (head->cat == IS_CMD)
	{
		while (head->arg[i])
		{
			tmp = convert_dollar_to_env(&head->arg[i], data, head->cat, head);
			if (tmp == -1)
				return (1);
			else
				i += tmp;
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
		if (expand_dispatch_conditions(head, data) == 1)
			return (1);
	}
	return (0);
}
