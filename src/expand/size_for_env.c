/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   size_for_env.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:45:16 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:51:58 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "minishell.h"
#include "tokenization.h"

int	strlen_for_var(char *str, t_state state)
{
	int	i;
	int	size;
	int	max;

	i = 0;
	size = 0;
	max = ft_strlen(str);
	while (i < max)
	{
		if ((str[i] == '\'' || str[i] == '\"') && state == NORMAL)
			size += 2;
		else if (str[i] == '\"' && state == D_QUOTE_STATE)
			size += 4;
		i++;
		size++;
	}
	return (size);
}

int	exit_code_size(int code)
{
	if (code < 10)
		return (1);
	if (code > 9 && code < 100)
		return (2);
	return (3);
}

int	name_size(char *str)
{
	int	size;

	size = 1;
	if (str[0] == '$' && str[1] == '?')
		return (2);
	while ((size_t)ft_strchr("$ \'\"\\.", str[size]) == 0)
		size++;
	return (size);
}

int	content_size(char *env_name, t_data *data, int name_size, t_state state)
{
	int	i;
	int	size;

	i = 0;
	size = 0;
	if (((size_t)ft_strchr(" \'\".", env_name[0]) != 0
			&& state == D_QUOTE_STATE) || env_name[0] == '\0')
		return (1);
	if (i == 0 && env_name[0] == '?')
		size = exit_code_size(data->exit_code);
	if (size != 0)
		return (size);
	while (data->env[i])
	{
		if (ft_strncmp(env_name, data->env[i], name_size) == 0
			&& data->env[i][name_size] == '=')
		{
			size += strlen_for_var(&data->env[i][name_size + 1], state);
			return (size);
		}
		i++;
	}
	return (size);
}

int	size_full_str(char *str, t_data *data)
{
	int		size;
	int		name;
	int		i;
	t_state	state;

	size = 0;
	i = 0;
	state = NORMAL;
	while (str[i])
	{
		state = define_state(str[i], state);
		if (str[i] == '$' && state != S_QUOTE_STATE)
		{
			name = name_size(&str[i]);
			size += content_size(&str[(i + 1)], data, (name - 1), state);
			i += name;
		}
		else
		{
			i++;
			size++;
		}
	}
	return (size + 1);
}
