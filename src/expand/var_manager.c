/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   var_manager.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:45:31 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:51:21 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "error.h"
#include "expand.h"
#include "free.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include "wildcards.h"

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
	int		index;

	if (cat == IS_INFILE || cat == IS_OUTFILE || cat == IS_APPEND
		|| cat == IS_HEREDOC)
		return (redirection_dispatch((*str), data, tds));
	expand_str = fill_str((*str), size_full_str((*str), data), data, NORMAL);
	if (!expand_str)
		return (-1);
	if (wildcard_in(expand_str) == true && cat != IS_HEREDOC)
	{
		index = wildcard_monitor(expand_str, tds);
		free(expand_str);
		return (index);
	}
	free(*str);
	(*str) = expand_str;
	return (1);
}

int	check_is_empty(char **arg, int j, int tmp)
{
	char	*del;

	if (arg[j][0] == '\0')
	{
		del = arg[j];
		while (arg[j + 1])
		{
			arg[j] = arg[j + 1];
			j++;
		}
		arg[j] = NULL;
		free(del);
		return (tmp - 1);
	}
	return (tmp);
}

int	expand_dispatch_conditions(t_tds *head, t_data *data, int i)
{
	int	tmp;

	if (head->cat != IS_CMD)
	{
		if (expand_dispatch(&head->cmd, data, head->cat, head) == -1)
			return (1);
	}
	else if (head->cat == IS_CMD)
	{
		while (head->arg[i])
		{
			tmp = expand_dispatch(&head->arg[i], data, head->cat, head);
			tmp = check_is_empty(head->arg, i, tmp);
			if (tmp == -1)
				return (1);
			while (i < (i + tmp))
			{
				remove_quotes(head->arg[i], NORMAL, 0, 0);
				i++;
				tmp--;
			}
		}
	}
	return (0);
}

int	expand_monitoring(t_tds *head, t_data *data)
{
	if (head->cat != IS_OR && head->cat != IS_AND && head->cat != IS_PIPE)
	{
		additional_tds_data(head);
		if (expand_dispatch_conditions(head, data, 0) == 1)
			return (1);
		if (head->cat != IS_CMD)
		{
			add_is_ambigous(data->tds, data->tds);
			fill_all_ambious(data->tds);
			if (head->is_ambigous == true)
			{
				ft_printf_err("%s : %s", head->cmd, AMBIGOUS_REDIR);
				return (1);
			}
		}
	}
	return (0);
}
