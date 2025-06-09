/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:44:02 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:52:54 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "expand.h"
#include "libft.h"
#include "minishell.h"
#include <stdio.h>

void	add_exit_code(char *str, int i, int code)
{
	if (code < 10)
		str[i] = (code % 10) + 48;
	if (code > 9 && code < 100)
	{
		str[i] = ((code / 10) % 10) + 48;
		str[i + 1] = (code % 10) + 48;
	}
	if (code > 99)
	{
		str[i] = ((code / 100) % 10) + 48;
		str[i + 1] = ((code / 10) % 10) + 48;
		str[i + 2] = (code % 10) + 48;
	}
}

void	add_var_content(char **str, t_env_expand env, t_data *data,
		t_state state)
{
	int	i;
	int	j;

	i = name_size(env.var);
	j = which_var(&env.var[1], data, i);
	if (j < 0)
	{
		if ((state == D_QUOTE_STATE && (size_t)ft_strchr("\"\'$ .",
					env.var[1]) != 0) || (state == NORMAL
				&& env.var[1] == '\0'))
			(*str)[env.i] = '$';
		if (env.var[0] == '$' && env.var[1] == '?')
			add_exit_code((*str), env.i, data->exit_code);
		return ;
	}
	while (data->env[j][i])
	{
		if (data->env[j][i] == '\'' || data->env[j][i] == '\"')
			env.i += add_quotes(&str, env.i, data->env[j][i], state);
		else
			(*str)[env.i] = data->env[j][i];
		env.i++;
		i++;
	}
	(*str)[env.i] = '\0';
}

char	*fill_str(char *old_str, int size, t_data *data, t_state state)
{
	int		i;
	int		j;
	char	*str;

	i = 0;
	j = 0;
	str = malloc(sizeof(char) * size);
	if (str == NULL)
		return (NULL);
	while (old_str[j])
	{
		state = define_state(old_str[j], state);
		if (old_str[j] == '$' && state != S_QUOTE_STATE && old_str[j])
		{
			add_var_content(&str, init_expand(&old_str[j], i), data, state);
			i += (content_size(&old_str[j + 1], data, (name_size(&old_str[j])
							- 1), state));
			j += (name_size(&old_str[j]));
		}
		else
			no_dollar_condition(str, old_str, &i, &j);
	}
	str[i] = '\0';
	return (str);
}
