/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:43:58 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:53:05 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "tokenization.h"

int	add_quotes(char ***str, int i, char quote_type, t_state state)
{
	char	add_quote;

	if (state == NORMAL)
	{
		if (quote_type == '\"')
			add_quote = '\'';
		else
			add_quote = '\"';
		(**str)[i] = add_quote;
		(**str)[i + 1] = quote_type;
		(**str)[i + 2] = add_quote;
		return (2);
	}
	if (quote_type == '\"')
	{
		(**str)[i] = '"';
		(**str)[i + 1] = '\'';
		(**str)[i + 2] = '"';
		(**str)[i + 3] = '\'';
		(**str)[i + 4] = '"';
		return (5);
	}
	(**str)[i] = '\'';
	return (0);
}

t_env_expand	init_expand(char *str, int i)
{
	t_env_expand	env;

	env.var = str;
	env.i = i;
	return (env);
}

void	no_dollar_condition(char *str, char *old_str, int *i, int *j)
{
	str[(*i)] = old_str[(*j)];
	(*i)++;
	(*j)++;
}

void	remove_quotes(char *str, t_state state, int i, int j)
{
	char	*read;

	read = str;
	while (read[i])
	{
		state = define_state(read[i], state);
		if ((read[i] != '\"' || state != D_QUOTE_STATE) && (read[i] != '\''
				|| state != S_QUOTE_STATE))
		{
			if ((read[i] != '\"' && read[i] != '\'' && state == NORMAL)
				|| state != NORMAL)
			{
				str[j] = read[i];
				j++;
			}
		}
		i++;
	}
	str[j] = '\0';
}

int	which_var(char *name, t_data *data, int name_size)
{
	int	i;

	i = 0;
	while (data->env[i])
	{
		if (ft_strncmp(name, data->env[i], (name_size - 1)) == 0
			&& data->env[i][name_size - 1] == '=')
			return (i);
		i++;
	}
	return (-1);
}
