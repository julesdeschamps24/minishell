#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

static bool	check_heredoc_quotes(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if ((size_t)ft_strchr("\'\"", str[i]) != 0)
			return (true);
		i++;
	}
	return (false);
}

static bool	check_exit_code(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '$')
		{
			if (str[i + 1] == '?')
				return (true);
		}
		i++;
	}
	return (false);
}

static void	additional_tds_data(t_tds *tds)
{
	int	i;

	i = 0;
	if (tds->cat == IS_CMD)
	{
		while (tds->arg[i] != NULL)
		{
			if (check_exit_code(tds->arg[i]) == true)
				tds->is_exit = true;
			i++;
		}
	}
	if (tds->cat != IS_HEREDOC && tds->cat != IS_CMD)
		tds->is_exit = check_exit_code(tds->cmd);
	else
		tds->heredoc_expand = check_heredoc_quotes(tds->cmd);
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
		{
			ft_printf_err("%s : %s", (*str), AMBIGOUS_REDIR);
			tds->is_ambigous = true;
			return (0);
		}
		if (result == 2)
			return (1);
	}
	expand_str = full_str_with_quotes((*str), size_need, data, NORMAL);
	if (!expand_str)
		return (1);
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
