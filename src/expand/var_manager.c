#include "minishell.h"
#include "error.h"
#include <stdio.h>
#include <stdlib.h>

int	convert_dollar_to_env(char **str, t_data *data, t_cat cat, t_tds *tds)
{
	int		size_need;
	char	*expand_str;
	int		result;

	size_need = size_full_str((*str), data);
	if (cat == IS_INFILE || cat == IS_OUTFILE || cat == IS_APPEND)
	{
		// result = ambious_redir_check((*str), data, size_need, NORMAL);
		// if (result == 1)
		// {
			// ft_printf_err("%s : %s", (*str), AMBIOUS_REDIR);
			// free_tds(tds);
			// tds = NULL;
			// return (0);
		// }
		// if (result == 2)
			// return (1);
	}
	expand_str = full_str_with_quotes((*str), size_need, data);
	if (!expand_str)
		return (1);
	remove_quotes(expand_str, NORMAL, 0, 0);
	if (cat == IS_CMD)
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
			if (convert_dollar_to_env(&head->arg[i], data, head->cat,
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
		if (redirection_for_expand(head, data) == 1)
			return (1);
	}
	return (0);
}
